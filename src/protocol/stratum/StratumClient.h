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

// Stratum Specific communication. Using Client for network, tracking user session, store credential
// handling job, submitting shares, handle pool error. 
// Base class for all Algorithm.

#ifndef STRATUMCLIENT_H
#define STRATUMCLIENT_H

#include "interface/IStratum.h"
#include "Client.h"
#include "3rdparty/uv/uv.h"
#include "network/Url.h"
#include "protocol/jobs/Job.h"
#include "protocol/SubmitResult.h"
#include "3rdparty/rapidjson/fwd.h"
#include "3rdparty/rapidjson/allocators.h"

#include <map>
#include <string>
#include <mutex>
#include <vector>
#include <memory>

class IBackend;
class IController;
class StratumClient: public IStratum, protected Client{
public:
DISABLE_COPY_MOVE_DEFAULT(StratumClient)

explicit StratumClient(uv_loop_t* loop);
virtual ~StratumClient();

enum SessionState
{
    NotLogin,
    Subscribed,
    Authorized
};

SessionState sessionState() const {return m_session;}
ShareStatus getAllShare() const final override  {return m_share;}
ShareStatus getGpuShare(uint32_t gpu) const final override;

private:
    // Timeout ms
    constexpr static uint64_t IdleTimeOut = 20*1000; // if no message when connect for 20 sec, reconnect.
    constexpr static uint64_t ResponseTimeOut = 20*1000; // if sent message is not respond within 20 second send reconnect.
    constexpr static uint64_t PingTimeOut = 5*1000; // Ping timeout, reconnect after.
    constexpr static uint64_t RetryTimeOut = 10*1000;
    constexpr static size_t maxBufferSize = 1024*16; // limit buffer so the server can't just spam messages
    constexpr static int SubscribeID = 1;
    constexpr static int AuthID = 2;
    constexpr static int PingID = 2000000000;         // 2,000,000,000 for Ping, no jumping or checking id when sending ping

    IBackend* m_backend = nullptr;
    std::string m_workerN, m_passwd, m_wallet;
    std::string m_buffer;
    SessionState m_session = NotLogin;
    Buffer m_target; // pool target
    std::shared_ptr <const Job> m_job = nullptr;
    bool m_pingSent = false;
    bool m_reconnect = false;
    bool m_retryPending = false;
    ShareStatus m_share;
    IController* m_controller = nullptr; // printing message

    void onConnected() override final; // what to do after Connected
    void onConnecting() override final;
    void onClosing() override final;
    void onError(int err) override final;
    void onDisconnecting() override final;
    void onDisconnected() override final;
    void onData(const char* data, size_t size) override final;
    void onSubclassTimeOut() override final;

    static void onAsync(uv_async_t* handle);
    void resetSession();
    int sendJson(const rapidjson::Document& doc);
    void sendAuthorize();
    void handleLine(const std::string& string);
    void failedLogin(int err);
    int poolErrCode(const rapidjson::Value& err);
    void countShare(int outcome, uint32_t gpu);
    void submitShare(const JobResult& result);

protected:
    virtual void onNotify(const rapidjson::Value& value) = 0;
    virtual void onSetTarget(const rapidjson::Value& value) = 0;
    void publishJob(std::shared_ptr<const Job> job);
    std::shared_ptr<const Job> currentJob() const {return m_job;}
    void setTarget(const Buffer& target) {m_target = target;}
    const Buffer& target() const {return m_target;}
    std::string user() const { 
        return m_workerN.empty() ? m_wallet : m_wallet + "." + m_workerN;
    }


    virtual void buildSubmitParams(const JobResult& result,
                               rapidjson::Value& params,
                                rapidjson::MemoryPoolAllocator<>& a) = 0;

public:
    // IStratum
    void stop() final override;
    int  login(const Url& host, const char* workerN, const char* wallet, const char* passwd) override;
    void WSubmit(std::shared_ptr<const JobResult> result) override; // must be async safe
    void setBackend(IBackend* backend) final override;
    void setController(IController* controller) final override;
//
//
// member for Share Submission
private:
    int m_nextId = 3; // always start at 3
    std::map<int, SubmitResult> m_pending; // share sent await result
    std::map<uint32_t, ShareStatus> m_gpuShare;
    std::vector<std::shared_ptr<const JobResult>> m_queue; // queue job result, send by worker.
    std::mutex m_queuemutex;
    uv_async_t* m_async = nullptr;
};

#endif