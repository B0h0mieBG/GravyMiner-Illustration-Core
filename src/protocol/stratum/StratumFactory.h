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

// Create specific Stratum subclass according to choosen algorithm

#ifndef STRATUMFACTORY_H
#define STRATUMFACTORY_H

#include <memory>
#include "algorithm/Algorithm.h"

class IStratum;
typedef struct uv_loop_t;
class StratumFactory{
public:
    StratumFactory() = delete;
    static std::unique_ptr<IStratum> create(Algorithm::Id algo, uv_loop_t* loop);
};

#endif