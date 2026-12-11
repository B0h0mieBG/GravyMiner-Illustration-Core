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

// GRAVY PROJECT
// Clock.h
// 
// Internal class for measuring time. Handle both monotonic and real machine time.

#ifndef CLOCK_H
#define CLOCK_H

#include <chrono>
#include <cstdint>

class Clock {
public:
Clock() = delete;

static uint64_t steadyMSec(){
    auto a = std::chrono::duration_cast<std::chrono::milliseconds>(SteadyClock::now().time_since_epoch()).count();
    return static_cast<uint64_t>(a);
}

static uint64_t systemMSec(){
    auto a = std::chrono::duration_cast<std::chrono::milliseconds>(SystemClock::now().time_since_epoch()).count();
    return static_cast<uint64_t>(a);
}

private:
    using SteadyClock = std::chrono::steady_clock;
    using SystemClock = std::chrono::system_clock;
};

#endif