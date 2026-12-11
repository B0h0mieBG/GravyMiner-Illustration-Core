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

#ifndef ICONTROLLER_H
#define ICONTROLLER_H

#include "tools/DisableCopyMove.h"
#include "tools/Color.h"
#include <cstdint>

class IController{
public:
IController() = default;
virtual ~IController() = default;
DISABLE_COPY_MOVE(IController)

static constexpr int shareAccepted = 1;
static constexpr int shareRejected = 2;
static constexpr int shareStale = 3;

// Communication to Logger
// print message and error. Severity determined by Controller 
// print (color, error code), print (color, share)
virtual void print(Color color, int code) = 0;
virtual void print(Color color, const char* what) = 0; // char with color
virtual void printGPU(uint32_t gpu, Color color, int code) = 0;

// use for normal printing, no color, not an error, and directly display text
virtual void print(const char* what) = 0;
// GPU share color is based on outcome. Green for accepted, red for rejected, yellow for stale.
virtual void printShare(int outcome, uint32_t gpu, uint64_t elapsedMs) = 0;

virtual void onStratumStopped() = 0;
};

#endif