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

#include "Client.h"
#include "3rdparty/uv.h"
#include "network/Url.h"
#include "error/ErrorHandler.h"
#include "network/tcp/TcpClient.h"
#include <cassert>

Client::Client(uv_loop_t* loop) : m_timer(this, loop), m_subclass_timer(this, loop), m_loop(loop), m_network(new TcpClient(loop, this))
{
    m_dns.data = this;
}

Client::~Client()
{
    assert(state() == Idle);
    delete m_network;
};

int Client::connect(const Url& url){
    if (state() != Idle) return static_cast<int>(NETWORK_ERR::NETWORK_BUSY_E);
    if (m_timer.isStarted()) return static_cast<int> (GENERAL_ERR::TIMER_E);

    auto i = url.isValid();
    if (!i){
        return static_cast <int> (POOL_ERR::ADDR_E);
    }
    m_url = url;
    // No need to check, just pass url and Network will perform the check
    if (m_network == nullptr){
        return static_cast<int> (NETWORK_ERR::INVAID_E);
    }

    addrinfo hints{};
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    int r = uv_getaddrinfo(m_loop, &m_dns, onDns, m_url.getURL(), nullptr, &hints);
    if (r < 0) return ErrorHandler::UVtoErrCode(r);

    m_state = SocketState::HostLookup;
    return 0;
}

int Client::send(const char* data, size_t size)
{
    if (state()!= Connected) return static_cast<int>(NETWORK_ERR::NETWORK_SEND_E);
    if (data == nullptr || size == 0) {return static_cast<int>(NETWORK_ERR::NETWORK_SEND_E);}
    return m_network->send(data, size);
}

void Client::onDns(uv_getaddrinfo_t* req, int status, addrinfo* res){
    auto* self = static_cast<Client*>(req->data);
    if (self->state() == Disconnecting){
        uv_freeaddrinfo(res);
        self->m_state = Idle;
        self->onDisconnected();
        return;
    }; // network closing
    
    if (status < 0){
        self->m_state = SocketState::Idle;
        self->m_timer.singleShot(kRetryMs);
        self->onError(ErrorHandler::UVtoErrCode(status));
        return;
    }
    char ip[INET_ADDRSTRLEN];
    uv_ip4_name(reinterpret_cast<const sockaddr_in*>(res->ai_addr), ip, sizeof(ip));
    Url target (ip, self->m_url.getPort(), self->m_url.isTLS());
    uv_freeaddrinfo(res);
    auto x = self->m_network->connect(target);
    if (x<0){
        self->m_state = Idle;
        self->m_timer.singleShot(kRetryMs);
        self->onError(x);
        return;
    } else {
        self->m_state = Connecting;
        self->onConnecting();
        return;
    }

}

void Client::onTimer(const Timer* timer){
    if (timer == &m_subclass_timer) { 
        onSubclassTimeOut();
        return;
    }
    auto r = connect(m_url);
    if (r<0) {
        onError(r);
        m_timer.singleShot(kRetryMs);
    }
}

void Client::disconnect(){
    m_timer.stop();
    if (state() == Idle) return;
    if (state() == Disconnecting) return;
    if (state() == HostLookup) {
        onDisconnecting();
        m_state = Disconnecting;
    }
    if (state() == Connecting || state() == Connected){
        onDisconnecting();
        m_state = Disconnecting;
        m_network->disconnect();
    }
    if (state() == Closing){
        onDisconnecting();
        m_state = Disconnecting;
    }
}

// Private Communication between Client and Network

void Client::netConnected(){
    m_state = Connected;
    onConnected();
}

void Client::netDisconnected(){
    m_state = Idle;
    onDisconnected();
}

void Client::netClosing(){
    if (state() == Disconnecting){
        m_state = Idle;
        onDisconnected();
        return;
    }
    m_state = Idle;
    m_timer.singleShot(kRetryMs);
    onClosing();
}

void Client::netError(int err){
    if (state() != Disconnecting) m_state = Closing;
    onError(err);
}

void Client::netData(const char* data, size_t size){
    if (state() != Connected) return;
    onData(data, size);
}

void Client::startSubclassTimer(uint64_t ms){
    m_subclass_timer.singleShot(ms);
}

void Client::stopSubclassTimer(){
    if (!m_subclass_timer.isStarted()) return;
    m_subclass_timer.stop();
}