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


// Interface for receiving data from network

#ifndef ICLIENT_H
#define ICLIENT_H

#include "tools/DisableCopyMove.h"
#include <cstddef>

class IClient{
public:
    IClient() = default;
    virtual ~IClient() = default;
    DISABLE_COPY_MOVE(IClient)
    

    virtual void netConnected() = 0;
    virtual void netDisconnected() = 0;
    virtual void netClosing() = 0;
    virtual void netError(int reason) = 0;
    virtual void netData(const char* str, size_t data) = 0;
};

#endif      //ICLIENT