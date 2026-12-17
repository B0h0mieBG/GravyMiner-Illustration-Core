// Copyright (c) 2026 B0h0mieBG. All rights reserved.

// This repo is published for viewing and educational reference only. No software is provided along with this source code.

// YOU MAY:

// - View and read source code.
// - Reference it for learning purposes.
// - Fork the code itself on GITHUB "AS IS" WITHOUT usage in other projects.

// YOU MAY NOT, without prior written permission or authorization from the author:

// - Use this source code in a whole or in part, in any other project, commercial or non commercial.
// - Copy, modify, merge or create derivative works with this source code.
// - Distribute, sublicense, or sell the copies of this code.

// THE SOURCE CODE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND.

#ifndef SUBMITRESULT_H
#define SUBMITRESULT_H

#include "tools/Clock.h"
#include "algorithm/Algorithm.h"
#include <string>
#include <cstdint>

struct SubmitResult{
    SubmitResult() = delete;

    SubmitResult(int64_t sequent, const std::string& jobid, uint64_t difficulty, uint64_t actual_difficulty, int64_t id, uint32_t deviceindex, Algorithm::Id algorithm = Algorithm::invalid):
        seq(sequent),
        Id(id),
        jobId(jobid),
        diff(difficulty),
        actualDif(actual_difficulty),
        deviceIndex(deviceindex),
        algo(algorithm),
        start(Clock::steadyMSec())
    {}

    inline void done() {
        elapsed = Clock::steadyMSec() - start;
    }

    int64_t seq         = 0;
    int64_t Id          = 0;
    std::string jobId;
    uint64_t diff       = 0;
    uint64_t actualDif  = 0;
    uint32_t deviceIndex = 0;
    uint64_t elapsed    = 0;
    Algorithm::Id algo  = Algorithm::invalid;

private:
    uint64_t start = 0;
};
#endif
