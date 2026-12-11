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

// URL class provide storage, and ability to manage Url for GRAVY.
// Storage of Website address (NO IP address storage) and Port.
// Reference API documents for URL class API.

#ifndef URL_H
#define URL_H

#include <stdint.h>
#include <string>
#include <cstring>

class Url{
public: 
    Url() = default;
    explicit Url(const char* url);
    Url(const char* url, int port);
    Url(const char* url, int port, bool tls);
    ~Url() = default;

    bool isTLS() const;
    bool isValid() const;
    bool parse(const char* url);
    bool parse(const char* url, int port);
    bool isEqual(const Url& other) const;

    inline const char* getURL() const           {return URL.data();}
    inline uint16_t getPort() const             {return Port;}
    inline void setUrl(const char* str){
        if (str==nullptr) return;
        URL=std::string(str, strlen(str));
    }
    inline void setPort(const uint16_t port)    {Port = port;}
    inline void setTls (const bool tls)         {Tls = tls;}

    inline bool operator!=(const Url& other)       {return !isEqual(other);}
    inline bool operator==(const Url& other)       {return isEqual(other);}
    inline Url& operator= (const Url& other)       {if (this != &other) { copy(other); } return *this;} 
    inline Url& operator= (Url &&other)            {move(other); return *this;}

private:
    void copy(const Url &other);
    void move(Url &other);

    std::string URL;
    uint16_t Port = 0;
    bool Tls = false;
};

#endif