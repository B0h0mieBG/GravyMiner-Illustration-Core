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

// TOOLS for doing TCP Connection. Owned by Client. 
// TCP directly use libUV socket.

#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include "interface/INetwork.h"
#include "3rdparty/uv.h"

class IClient;
class TcpClient : public INetwork {
public:
    TcpClient(uv_loop_t* loop, IClient* client);
    ~TcpClient() override;

    int connect(const Url& host) override;
    int send(const char* data, size_t size) override;
    void disconnect() override;

private:
    // private callback for libuv, all these function are callback from libUV.
    // It is safe to reinterprint cast UV calls.
    enum class NetworkState {
        Disconnecting,
        Connecting,
        Connected,
        Idle
    };

    static void onConnected(uv_connect_t* req, int status);
    static void onRead(uv_stream_t* stream, ssize_t nread, const uv_buf_t* buf);
    static void onWrite(uv_write_t* req, int status);
    static void onClosed(uv_handle_t* handle); // accidental
    static void onDisconnected(uv_handle_t* handle); // intentional
    static void allocBuffer(uv_handle_t* handle, size_t suggested, uv_buf_t* buf);
    void onError(int uvErr);     // call when error, this sent net error and keep connection open

    NetworkState      m_state = NetworkState::Idle;  // current state of the connection
    uv_loop_t*        m_loop;
    uv_tcp_t          m_tcp;       // TCP handle — embedded, not a pointer
    uv_connect_t      m_connect;   // connect request — reused per connection
    IClient*          m_client; // GRAVY error code, read and reset in onClosed
};

#endif
