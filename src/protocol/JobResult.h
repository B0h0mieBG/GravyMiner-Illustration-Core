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

// Holding template for worker's found result.

#ifndef JOBRESULT_H
#define JOBRESULT_H

#include "tools/Buffer.h"
#include "algorithm/Algorithm.h"
#include <string>
#include <cstdint>

struct JobResult{
    virtual ~JobResult() = default;

    std::string jobId;
    uint64_t nonce       = 0;
    uint64_t difficulty  = 0;
    uint32_t deviceIndex = 0;
    Algorithm::Id algo   = Algorithm::invalid;
};

struct ProgPowJobResult : public JobResult{
    Buffer headerHash;
    Buffer mixHash;
};

#endif