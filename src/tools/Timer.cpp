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

#include "Timer.h"
#include "interface/ITimer.h"
#include "error/ErrorHandler.h"

Timer::Timer(ITimer *timer): Itimer(timer){
    init();
}

Timer::Timer(ITimer* timer, uv_loop_t* loop): Itimer(timer){
    initOnExistingLoop(loop);
}

Timer::~Timer(){
    stop();
    uv_close(reinterpret_cast<uv_handle_t*> (m_timer), [](uv_handle_t* handle){
        delete reinterpret_cast<uv_timer_t*>(handle);
    });
}

void Timer::setRepeat(uint64_t repeat){
    uv_timer_set_repeat(m_timer, repeat);
}

int Timer::singleShot(uint64_t timeout){
    stop();
    return start(timeout, 0);
}

int Timer::start(uint64_t timeout, uint64_t repeat){
    if (isStarted()) {
        return static_cast<int>(GENERAL_ERR::TIMER_START_E);
    }
    uv_timer_start(m_timer, onTimer, timeout, repeat);
}

int Timer::stop(){
    if (!isStarted()) {
        return static_cast<int>(GENERAL_ERR::TIMER_STOP_E);
    }
    setRepeat(0);
    uv_timer_stop(m_timer);
}

void Timer::init(){
    m_timer = new uv_timer_t;
    m_timer->data = this; // uv_timer_t.data() = Timer();
    uv_timer_init(uv_default_loop(), m_timer);
}

void Timer::onTimer(uv_timer_t *uv_timer){
    const auto timer = static_cast<Timer*> (uv_timer->data);
    timer->Itimer->onTimer(timer);
}

void Timer::initOnExistingLoop(uv_loop_t* loop){
    m_timer = new uv_timer_t;
    m_timer->data = this;
    uv_timer_init(loop, m_timer);
}

int Timer::pause(){
    if (!isStarted()) {
        return;
    }
    m_remain = uv_timer_get_due_in(m_timer);
    uv_timer_stop(m_timer);
}

int Timer::resume(){
    start(m_remain, 0);
}

bool Timer::isStarted() const{
    return uv_is_active(reinterpret_cast<const uv_handle_t*>(m_timer)) != 0;
}