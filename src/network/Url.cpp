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

#include "Url.h"
#include <cstring>
#include <string>
#include <charconv>

// Parse Url, url class don't hold ip address
Url::Url(const char* url){ // parse url that include port in it.
    parse(url);
}

Url::Url(const char* url, int port){ // parse url with seperate port
    parse(url, port);
}

Url::Url(const char* url, int port, bool tls){ // Directly set url without parsing
    parse (url, port);
    setTls(tls);
}

bool Url::isTLS() const{
    return Tls;
}

bool Url::isValid() const{
    return !URL.empty() && Port>0; // if port> 0 and url is not null, it valid
}

bool Url::isEqual(const Url &other) const{
    return URL == other.URL && Port == other.Port && Tls == other.Tls;
}

bool Url::parse(const char* url){
if (url == nullptr) return false;
bool tls = false;

// auto trim address. stratum+tcp://gravy:3350 -> gravy:3350
static const char kTcp[] = "stratum+tcp://";
static const char kSsl[] = "stratum+ssl://";
if (strncmp(url, kTcp, sizeof(kTcp) -1) == 0) {
    url += sizeof(kTcp)-1;
} else if (strncmp(url, kSsl, sizeof(kSsl) -1) == 0){
    url += sizeof(kSsl)-1;
    tls = true;
}

const char* colon = strrchr(url, ':');
if (colon == nullptr || colon == url || colon[1] == '\0'){
    return false;
}

if (strstr(url, "://") != nullptr) return false;

auto begin = colon+1;
auto end = url+strlen(url);
unsigned int port = 0;

auto [ptr, ec] = std::from_chars(begin, end, port);
if (ec!= std::errc() || ptr != end || port == 0 || port > 65535) {
    return false;
}

std::string host (url, colon - url);
setUrl(host.c_str());
Port = static_cast<uint16_t>(port);
Tls = tls;
return true;
}

bool Url::parse(const char* url, int port){
    if (url == nullptr) return false;
    bool tls = false;

    static const char kTcp[] = "stratum+tcp://";
    static const char kSsl[] = "stratum+ssl://";
    if (strncmp(url, kTcp, sizeof(kTcp) - 1) == 0) {
        url += sizeof(kTcp) - 1;
    } else if (strncmp(url, kSsl, sizeof(kSsl) - 1) == 0) {
        url += sizeof(kSsl) - 1;
        tls = true;
    }

    if (strstr(url, "://") != nullptr) return false;     // unknown scheme
    if (url[0] == '\0') return false;                    // empty host
    if (strchr(url, ':') != nullptr) return false;       // port given twice
    if (port < 1 || port > 65535) return false;          // out of range

    setUrl(url);
    Port = static_cast<uint16_t>(port);
    Tls = tls;
    return true;
}

void Url::move(Url& other){
    URL = std::move(other.URL);
    Port = other.Port;
    Tls = other.Tls;
}

void Url::copy(const Url& other){
    URL = other.URL;
    Port = other.Port;
    Tls = other.Tls;
}