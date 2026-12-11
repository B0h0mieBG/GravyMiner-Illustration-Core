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

#ifndef PROGPOW_DEFAULT_STRATUM_CLIENT_H
#define PROGPOW_DEFAULT_STRATUM_CLIENT_H

#include "protocol/stratum/ProgPow/ProgPowStratumClient.h"
#include "protocol/jobs/ProgPow/default/default.h"

class ProgPowDefaultStratumClient : public ProgPowStratumClient{
public:
    explicit ProgPowDefaultStratumClient(uv_loop_t* loop) : ProgPowStratumClient(loop){};
private:
    std::shared_ptr<ProgPowJob> createJob() const override {
        return std::make_shared<ProgPowDefaultJob>();
    }
};

#endif