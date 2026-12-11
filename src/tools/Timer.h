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

#ifndef TIMER_H
#define TIMER_H

#include "3rdparty/uv.h"
#include "tools/DisableCopyMove.h"
#include <cstdint>

class ITimer;
class Timer{
private:
    void init();
    void initOnExistingLoop(uv_loop_t *loop);
    static void onTimer(uv_timer_t *time);
    
    ITimer *Itimer;
    uv_timer_t *m_timer = nullptr;
    uint64_t m_remain = 0;

public:
    DISABLE_COPY_MOVE(Timer);

    explicit Timer(ITimer *ITimer);
    explicit Timer(ITimer *ITimer, uv_loop_t* loop);
    ~Timer();

    void setRepeat(uint64_t repeat);
    int singleShot(uint64_t timeout); // one time

    int start(uint64_t timeout, uint64_t repeat);
    int stop();
    int pause();
    int resume();
    bool isStarted() const;
};


#endif