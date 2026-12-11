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

#ifndef ALGORITHM_PROGPOW_H
#define ALGORITHM_PROGPOW_H

#include <cstdint>

struct AlgorithmProgPow{
    // ── ProgPoW tuning parameters ─────────────────────────────────────────────
    static constexpr uint32_t PERIODLENGTH = 10; // blocks before random program changes
    static constexpr uint32_t LANES       = 16;     // parallel lanes per hash instance
    static constexpr uint32_t REGS        = 32;     // register file size
    static constexpr uint32_t DAG_LOADS   = 4;      // DAG uint4 loads per lane
    static constexpr uint32_t CNT_DAG     = 64;     // DAG accesses per loop (same as Ethash)
    static constexpr uint32_t CNT_CACHE   = 11;     // cache accesses per loop
    static constexpr uint32_t CNT_MATH    = 18;     // math operations per loop
    static constexpr uint32_t CACHE_BYTE  = 16*1024; // size of the cached dag

    static constexpr uint32_t EPOCH_LENGTH = 12000; // blocks per epoch (Telestai-specific)
                                                     // different from Ravencoin (7500)
                                                     // different from Ethereum (30000)

    static constexpr uint32_t period(uint64_t height){
        return static_cast<uint32_t>(height/PERIODLENGTH);
    }

    AlgorithmProgPow() = delete;
};
#endif