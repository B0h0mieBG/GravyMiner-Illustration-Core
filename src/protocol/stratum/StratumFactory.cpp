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

#include "StratumFactory.h"
#include "interface/IStratum.h"
#include "3rdparty/uv/uv.h"
#include "protocol/stratum/ProgPow/Meraki/MerakiStratumClient.h"
#include "protocol/stratum/ProgPow/default/default.h"

std::unique_ptr<IStratum> StratumFactory::create(Algorithm::Id algo, uv_loop_t* loop){
    switch (algo){
        
    case Algorithm::Id::meraki:
        return std::make_unique<MerakiStratumClient>(loop);
    case Algorithm::Id::progpow:
        return std::make_unique<ProgPowDefaultStratumClient>(loop);
    default: return nullptr;
    }
}