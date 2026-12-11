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

#ifndef MERAKI_STRATUM_CLIENT_H
#define MERAKI_STRATUM_CLIENT_H

// Coin-specific ProgPoW stratum client for Meraki (Telestai).
// All this has to do is just create the specific algorithm job for the base class.

#include "protocol/stratum/ProgPow/ProgPowStratumClient.h"
#include "protocol/jobs/ProgPow/Meraki/MerakiJob.h"

#include <memory>

class MerakiStratumClient : public ProgPowStratumClient {
public:
    explicit MerakiStratumClient(uv_loop_t* loop) : ProgPowStratumClient(loop) {}
protected:
    std::shared_ptr<ProgPowJob> createJob() const override {
        return std::make_shared<MerakiJob>();
    }
};

#endif
