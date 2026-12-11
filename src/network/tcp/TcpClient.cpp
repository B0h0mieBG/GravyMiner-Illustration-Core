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

// libuv-based async TCP client

#include "TcpClient.h"
#include "interface/IClient.h"
#include "network/Url.h"
#include "error/ErrorHandler.h"

#include <cstring>

TcpClient::TcpClient(uv_loop_t* loop, IClient* client)
    : m_loop(loop), m_client(client)
{}

TcpClient::~TcpClient()
{
    // Handles must be closed via close() before destruction.
    // The destructor must not call close() because it's async and the
    // object memory would be freed before the close callbacks fire.
}

struct WriteRequest {
    uv_write_t req;   // must be first — libuv casts the pointer directly
    char*      buf;
    TcpClient* self;
};

int TcpClient::connect(const Url& url)
{
    if (m_state != NetworkState::Idle) {
        return toInt(NETWORK_ERR::NETWORK_BUSY_E); // network already connected
    }

    // Check if the provided url is an ip
    sockaddr_in addr{};
    auto i = uv_ip4_addr(url.getURL(), static_cast<int> (url.getPort()), &addr);  // fills sockaddr_in from IP string + port
    if (i<0) {
        return ErrorHandler::UVtoErrCode(i); // Address not reachable
    }

    auto r = uv_tcp_init(m_loop, &m_tcp);
    if (r<0) {
        return ErrorHandler::UVtoErrCode(r); // handle never opened, nothing to close
    }
    m_tcp.data = this;
    m_connect.data = this;

    // uv_tcp_connect starts the async connect — calls onConnected when done
    auto x = uv_tcp_connect(&m_connect, &m_tcp,
                   reinterpret_cast<const sockaddr*>(&addr),
                   onConnected);
    if (x<0){
        // the handle IS open now, so it must be closed before connect() can be called again.
        // Client already gets the error as the return value, so close silently:
        // the callback only resets the state, it does not notify Client.
        m_state = NetworkState::Disconnecting;
        uv_close(reinterpret_cast<uv_handle_t*>(&m_tcp), [](uv_handle_t* handle) {
            static_cast<TcpClient*>(handle->data)->m_state = NetworkState::Idle;
        });
        return ErrorHandler::UVtoErrCode(x); // Connection refused
    }
    m_state = NetworkState::Connecting;
    return 0;
}

int TcpClient::send(const char* data, size_t size)
{
    if (m_state != NetworkState::Connected) {
        return toInt(NETWORK_ERR::NETWORK_SEND_E); // send error
    }
    auto* w = new WriteRequest;
    w->buf = new char[size];
    memcpy(w->buf, data, size);
    w->self = this;
    uv_buf_t buf = uv_buf_init(w->buf, static_cast<unsigned int>(size));
    int r = uv_write (&w->req, reinterpret_cast<uv_stream_t*>(&m_tcp), &buf, 1, onWrite);
    if (r<0){
        delete[] w->buf;
        delete w;
        return ErrorHandler::UVtoErrCode(r);
    }
    return 0;
}

void TcpClient::disconnect()
{
    if (m_state == NetworkState::Connected || m_state == NetworkState::Connecting) {
        m_state = NetworkState::Disconnecting;
        uv_close(reinterpret_cast<uv_handle_t*>(&m_tcp), onDisconnected);
    } else{
        return;
    }
}

void TcpClient::onError(int uvErr)
{
    if (m_state == NetworkState::Disconnecting || m_state == NetworkState::Idle) return;
    m_state = NetworkState::Disconnecting;
    uv_close(reinterpret_cast<uv_handle_t*>(&m_tcp), onClosed);
    m_client->netError(ErrorHandler::UVtoErrCode(uvErr));
}

void TcpClient::onConnected(uv_connect_t* req, int status)
{
    auto* self = static_cast<TcpClient*>(req->data);
    if (status == UV_ECANCELED) {
        return; // disconnect() was called while connecting: onDisconnected reports it
    }
    if (status < 0) {
        self->onError(status);
        return;
    }
    auto r = uv_read_start(reinterpret_cast<uv_stream_t*>(&self->m_tcp), allocBuffer, onRead);
    if (r < 0) {
        self->onError(r);
        return;
    }
    self->m_state = NetworkState::Connected;
    self->m_client->netConnected();
}

void TcpClient::onRead(uv_stream_t* stream, ssize_t nread, const uv_buf_t* buf)
{
    auto* self = static_cast<TcpClient*>(stream->data);
    if (nread<0){
        self->onError(static_cast<int>(nread)); // UV_EOF = pool closed the connection
    } else if (nread>0){
        self->m_client->netData(buf->base, static_cast<size_t>(nread));
    }
    delete[] buf->base;
}

void TcpClient::onWrite(uv_write_t* req, int status)
{
    auto* write = reinterpret_cast<WriteRequest*>(req);
    if (status <0 && status != UV_ECANCELED) {
        // report only: onRead sees the same broken connection and closes it
        write->self->m_client->netError(ErrorHandler::UVtoErrCode(status));
    }
    delete[] write->buf;
    delete write;
}

void TcpClient::onDisconnected(uv_handle_t* handle){
    auto* self = static_cast<TcpClient*> (handle->data);
    self->m_state = NetworkState::Idle;
    self->m_client->netDisconnected(); // nothing after this: Client may destroy us here
}

void TcpClient::onClosed(uv_handle_t* handle)
{
    auto* self = static_cast<TcpClient*>(handle->data);
    self->m_state = NetworkState::Idle;
    self->m_client->netClosing(); // nothing after this: Client may destroy us here
}

void TcpClient::allocBuffer(uv_handle_t* /*handle*/, size_t suggested, uv_buf_t* buf)
{
    buf->base = new char[suggested];
    buf->len = suggested;
}
