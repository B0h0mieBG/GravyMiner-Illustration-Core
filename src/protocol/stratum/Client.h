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

// Client owned the network. It allow subclass connecting to the internet.
// It does DNS translation, control timers, and keep state machine.

#ifndef CLIENT_H
#define CLIENT_H

#include "tools/DisableCopyMove.h"
#include "interface/IClient.h"
#include "interface/INetwork.h"
#include "interface/ITimer.h"
#include "tools/Timer.h"
#include "network/Url.h"

#include <cstdint>

class Client : private IClient, private ITimer {
private:
    static constexpr uint64_t kRetryMs = 5000;
    Url m_url;
    INetwork* m_network;

    uv_getaddrinfo_t m_dns{};
    Timer m_timer;
    uv_loop_t* m_loop;
public:
    DISABLE_COPY_MOVE(Client)
    explicit Client(uv_loop_t* loop);
    virtual ~Client();

    enum SocketState 
    {
    Idle,
    HostLookup,
    Connecting,
    Connected,
    Closing, // accidental
    Disconnecting, // user request
    // State machine: Idle -> HostLookup -> Connecting -> Connected -> Disconnecting -> Idle, IF Error, Closing -> Idle -> HostLookup
    // State machine will change to closing only when netError(int) is received.
    };
    const SocketState state() const { return m_state; } // read only
    const Url& url() const {return m_url;}

private:
    // onDNS will call connect from network, onTimer is wakeup when timer is fire
    static void onDns(uv_getaddrinfo_t* req, int status, addrinfo* address);
    void onTimer(const Timer* timer) override;
    SocketState m_state = Idle;

    Timer m_subclass_timer;
protected: // Subclass related
    int connect(const Url& url); // connect only start host lookup
    void disconnect();
    int send(const char* data, size_t size); // send data

    void startSubclassTimer(uint64_t ms);
    void stopSubclassTimer();

    virtual void onConnected() = 0; // what to do after Connected
    virtual void onConnecting() = 0;
    virtual void onClosing() = 0;
    virtual void onError(int err) = 0;
    virtual void onDisconnecting() = 0;
    virtual void onDisconnected() = 0;
    virtual void onData(const char* data, size_t size) = 0;
    virtual void onSubclassTimeOut() = 0;

private: // Communication from Network to IClient
    void netConnected() override;
    void netDisconnected() override;
    void netClosing() override;
    void netError(int) override;
    void netData(const char* data, size_t size) override;
};

#endif