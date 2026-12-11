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


#ifndef IBACKEND_H
#define IBACKEND_H

#include "tools/DisableCopyMove.h"
#include <memory>

class Job;
class IBackend{
public:
    DISABLE_COPY_MOVE (IBackend)
    IBackend() = default;
    virtual ~IBackend() = default;

    virtual void setJob(std::shared_ptr<const Job> job) = 0;
};

#endif