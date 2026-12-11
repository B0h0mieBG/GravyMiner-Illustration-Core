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

#ifndef ISTRATUM_H
#define ISTRATUM_H

#include "tools/DisableCopyMove.h"
#include "protocol/JobResult.h"
#include "protocol/ShareStatus.h"

#include <memory>
#include <cstdint>

class Url;
class IBackend;
class IController;
class IStratum{
public:
    DISABLE_COPY_MOVE (IStratum)
    IStratum() = default;
    virtual ~IStratum() = default;
    
    virtual int login(const Url& url, const char* workerN, const char* wallet, const char* passwd) = 0;
    virtual void WSubmit(std::shared_ptr<const JobResult> result) = 0; // Worker submit result to Stratum.
    virtual void stop() = 0;
    // For Job template, it will be push from stratum to IWorker when it is done building.

    virtual ShareStatus getAllShare() const = 0;
    virtual ShareStatus getGpuShare(uint32_t gpu) const = 0;
    virtual void setBackend(IBackend* backendInterface) = 0;
    virtual void setController(IController* controller) = 0;
};

#endif