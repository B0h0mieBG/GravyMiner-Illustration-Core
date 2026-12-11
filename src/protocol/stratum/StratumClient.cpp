// Copyright (c) 2026 B0h0mieBG. All right reserved.

// This repo is published for viewing and educational reference only. No software is provided along with this source code.

// YOU MAY:

// - View and read source code.
// - Reference it for learning purposes.
// - Fork the code itself on GITHUB "AS IS" WITHOUT usage in other projects.

// YOU MAY NOT, without prior written permission or authorization from the author:

// - Use this source code in a whole or in part, in any other project, commercial or non commercial.
// - Copy, modify, merge or create derivative works with this source code.
// - Distribute, sublicense, or sell the copies of this code.

// THE SOURCE CODE PROVIDED "AS IS", WITHOUT WARRENTY OF ANY KIND.

#include "StratumClient.h"
#include "error/ErrorHandler.h"
#include "json/Json.h"
#include "3rdparty/rapidjson/document.h"
#include "3rdparty/rapidjson/writer.h"
#include "3rdparty/rapidjson/stringbuffer.h"
#include "3rdparty/rapidjson/allocators.h"
#include "interface/IBackend.h"
#include "interface/IController.h"
#include "tools/Color.h"

#include <cassert>
#include <cstring>

void StratumClient::resetSession(){
    assert(m_backend);
    m_buffer.clear();
    m_session = SessionState::NotLogin;
    m_job = nullptr;
    m_target.clear();
    m_pingSent = false;
    m_nextId = 3;
    m_backend->setJob(nullptr);
    m_pending.clear();
    std::lock_guard<std::mutex> lock(m_queuemutex);
    m_queue.clear();
}

void StratumClient::publishJob(std::shared_ptr<const Job> job){
    if (!job) return;
    m_job = job;
    if (m_session == Authorized && m_backend){
        m_backend->setJob(m_job);
    }
}

int StratumClient::login(const Url& host, const char* workerN, const char* wallet, const char* passwd)
{
    if (!m_controller) return toInt(GENERAL_ERR::CONTROLLER_E);
    if (!m_backend) return toInt(GENERAL_ERR::BACKEND_E);
    if (!wallet || wallet[0] == '\0') return toInt(POOL_ERR::WALLET_E);
    m_wallet = wallet;
    m_workerN = workerN ? workerN : "x";
    m_passwd = passwd ? passwd : "x";
    return connect(host);
}

StratumClient::StratumClient(uv_loop_t* loop) : Client(loop)
{
    m_async = new uv_async_t;
    uv_async_init(loop, m_async, onAsync);
    m_async->data = this;
    uv_unref(reinterpret_cast <uv_handle_t*> (m_async));
}

StratumClient::~StratumClient(){
    if (m_async){
        uv_close(reinterpret_cast<uv_handle_t*> (m_async), [](uv_handle_t* h){
            delete reinterpret_cast<uv_async_t*> (h);
        });
        m_async = nullptr;
    }
}

void StratumClient::onAsync(uv_async_t* handle)
{
    auto* self = static_cast<StratumClient*>(handle->data);
    std::vector<std::shared_ptr<const JobResult>> results;
    {
        std::lock_guard<std::mutex> lock(self->m_queuemutex);
        results.swap(self->m_queue);
    }

    // If not login
    if (self->m_session != Authorized) return;
    for (const auto& result: results){
        self->submitShare(*result);
    }
}

void StratumClient::stop() {
    m_reconnect = false;
    m_retryPending = false;
    stopSubclassTimer();

    if (state() == Idle) {               // between retries: nothing to close
        disconnect();                    
        resetSession();
        m_controller->onStratumStopped();
        return;
    }
    disconnect();                        // onDisconnected will report the stop
}

void StratumClient::WSubmit(std::shared_ptr<const JobResult> result){
    {
        std::lock_guard<std::mutex> lock(m_queuemutex);
        m_queue.push_back(std::move(result));
    }
    uv_async_send(m_async);
}

void StratumClient::setBackend(IBackend* backend){
    m_backend = backend;
    if (m_backend && m_job && m_session == Authorized){
        m_backend->setJob(m_job);
    }
}

void StratumClient::setController(IController* controller){
    m_controller = controller;
}

int StratumClient::sendJson(const rapidjson::Document& doc){
    rapidjson::StringBuffer buff;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buff);
    doc.Accept(writer);

    std::string line (buff.GetString(), buff.GetSize());
    line += '\n';
    return send(line.data(), line.size());
}

void StratumClient::onConnecting(){
    m_controller->print("Connecting to pool");
}

void StratumClient::onConnected(){
    auto doc = Json::create("mining.subscribe", SubscribeID);
    sendJson(doc);
    startSubclassTimer(ResponseTimeOut);
}

void StratumClient::onError(int err){
    assert(m_controller);
    m_controller->print(Color::Red, err);
}

void StratumClient::onClosing(){
    resetSession();
    assert(m_controller);
    m_controller->print(Color::Yellow, "Connection lost, reconnecting");
}

void StratumClient::onDisconnecting(){
    m_controller->print(m_reconnect? "reconnecting": "disconnecting");
}

void StratumClient::onDisconnected(){
    resetSession();
    if (m_reconnect){
        m_reconnect = false;
        m_retryPending = true;
        startSubclassTimer(RetryTimeOut);
        return;
    }
    m_controller->print("disconnected");
    m_controller->onStratumStopped();
}

void StratumClient::onSubclassTimeOut(){
    if (m_retryPending) {
        m_retryPending = false;
        int r = connect(url());
        if (r < 0) {
            m_controller->print(Color::Red, r);
            m_retryPending = true;
            startSubclassTimer(RetryTimeOut);
        }
        return;
    }

    if (!m_pingSent) {
        auto doc = Json::create("mining.ping", PingID);
        sendJson(doc);
        m_pingSent = true;
        startSubclassTimer(PingTimeOut);
        return;
    }
    m_reconnect = true;
    disconnect();
}

void StratumClient::onData(const char* data, size_t size){
    m_buffer.append(data, size);

    size_t pos;
    while ((pos = m_buffer.find('\n')) != std::string::npos) {
        std::string line = m_buffer.substr(0, pos);
        m_buffer.erase(0, pos+1);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        m_pingSent = false;
        startSubclassTimer(IdleTimeOut);
        handleLine(line);
    }

    if (m_buffer.size() > maxBufferSize){
        m_reconnect = true;
        disconnect();
    }
}

// Still Correcting
void StratumClient::handleLine(const std::string& line){
    using namespace rapidjson;
    Document doc;
    doc.Parse(line.data(), line.size());
    if (doc.HasParseError() || !doc.IsObject()){
        m_controller->print(Color::Red, toInt(JSON_ERR::PARSE_E));
        return;
    }

    // 1. the pool tell it has method
    const char* method;
    if (Json::getChar(doc, "method", method) == noErr){
        int err;
        const auto& params = Json::getArray(doc, "params", err);
        if (err == noErr){
        if (strcmp(method, "mining.notify") == 0) onNotify(params);
        else if (strcmp(method, "mining.set_target") == 0) onSetTarget(params);
        }
        return;
    }

    // 2. pool sent reply
    int id = -1, a, b;
    Json::getInt(doc, "id", id);
    const rapidjson::Value& error = Json::getValue(doc, "error", a);
    const rapidjson::Value& result = Json::getValue(doc, "result", b);
    auto ok = error.IsNull() && !result.IsNull();

    if (id < 1) return;
    if (id == PingID) return;
    if (id == SubscribeID){
        if (!ok){failedLogin(toInt(PROTOCOL_ERR::SUB_E)); return;}
        m_session = Subscribed;
        sendAuthorize();
        return;
    }

    if (id == AuthID){
        bool authorized = false;        // not a clear "true" from the pool = failed login
        Json::getBool(doc, "result", authorized);
        if (!ok || !authorized){
            failedLogin(poolErrCode(error));
            return;
        }
        m_session = Authorized;
        m_controller->print("authorized");
        if (m_job && m_backend) m_backend->setJob(m_job);
        return;
    }

    // 3. Submit Share
    auto it = m_pending.find(id);
    if (it == m_pending.end()) return;
    
    SubmitResult& share = it->second;
    share.done();

    int outcome;
    bool accepted = false;
    if (ok && Json::getBool(doc, "result", accepted) == noErr && accepted){   // "result": false = rejected
        outcome = IController::shareAccepted;
    } else if (poolErrCode(error) == toInt(PROTOCOL_ERR::JOB_E)){ 
        outcome = IController::shareStale;
    } else {
        outcome = IController::shareRejected;
    };

    countShare(outcome, share.deviceIndex);
    m_controller->printShare(outcome, share.deviceIndex, share.elapsed);
    m_pending.erase(it);
}

void StratumClient::sendAuthorize(){
    // {"id":2,"jsonrpc":"2.0","method":"mining.authorize","params":["wallet.worker","passwd"]}
    auto u = user();

    rapidjson::Document temp;
    auto& a = temp.GetAllocator();
    rapidjson::Value params (rapidjson::kArrayType);
    params.PushBack(rapidjson::Value(u.c_str(), a), a);
    params.PushBack(rapidjson::Value(m_passwd.c_str(), a), a);

    auto doc = Json::create("mining.authorize", AuthID, params);
    sendJson(doc);
}

void StratumClient::failedLogin(int err){
    m_controller->print(Color::Red, err);
    m_controller->print("Login Error: Please check your address and worker");
    m_reconnect = true;
    disconnect();
}

void StratumClient::countShare(int outcome, uint32_t gpu){
    ShareStatus& g = m_gpuShare[gpu];
    switch(outcome){
        case IController::shareAccepted: m_share.accepted++; g.accepted++; break;
        case IController::shareRejected: m_share.rejected++; g.rejected++; break;
        case IController::shareStale: m_share.stale++; g.stale++; break;
    }
}

int StratumClient::poolErrCode(const rapidjson::Value& err){
    int code = 0;                       // stays 0 if the pool sent no code -> OTHER_E
    if (err.IsArray() && !err.Empty() && err[0].IsInt()){
        code = err[0].GetInt();
    } else if (err.IsObject()){
        Json::getInt(err, "code", code);
    }

    switch (code){
        case 21: return toInt(PROTOCOL_ERR::JOB_E);
        case 22: return toInt(PROTOCOL_ERR::DUB_E);
        case 23: return toInt(PROTOCOL_ERR::DIFFICULTY_E);
        case 24: return toInt(PROTOCOL_ERR::AUTH_E);
        case 25: return toInt(PROTOCOL_ERR::SUB_E);
    }
    if (code >= -32768 && code <= -32000) return code;               // JSON-RPC, already registered
    return toInt(PROTOCOL_ERR::OTHER_E);
}

ShareStatus StratumClient::getGpuShare(uint32_t gpu) const{
    auto it = m_gpuShare.find(gpu);
    return it != m_gpuShare.end() ? it->second : ShareStatus{}; 
}

void StratumClient::submitShare(const JobResult& result) {
    const int id = m_nextId++;

    rapidjson::Document temp;
    rapidjson::Value params(rapidjson::kArrayType);
    buildSubmitParams(result, params, temp.GetAllocator());

    auto doc = Json::create("mining.submit", id, params);
    if (sendJson(doc) < 0) return;

    m_pending.emplace(id, SubmitResult(id, result.jobId, result.difficulty, 0,
                                       id, result.deviceIndex, result.algo));
}