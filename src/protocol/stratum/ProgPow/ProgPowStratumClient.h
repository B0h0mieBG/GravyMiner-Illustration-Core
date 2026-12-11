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

// Middle Stratum Class. Main Client per Algorithm handle "HOW TO" for the specific algorithm
// Build the template for submitting, handle notify and setTarget from the pool.

#ifndef PROGPOWSTRATUMCLIENT_H
#define PROGPOWSTRATUMCLIENT_H

#include "protocol/stratum/StratumClient.h"
#include "3rdparty/rapidjson/fwd.h"
#include "protocol/jobs/ProgPow/ProgPowJob.h"
#include "3rdparty/rapidjson/allocators.h"

class ProgPowStratumClient : public StratumClient {
public:
    DISABLE_COPY_MOVE_DEFAULT(ProgPowStratumClient)

    explicit ProgPowStratumClient(uv_loop_t* loop) : StratumClient(loop) {}
protected:
    void onNotify(const rapidjson::Value& value) override;
    void onSetTarget(const rapidjson::Value& value) override;
    void buildSubmitParams(const JobResult& result,
                               rapidjson::Value& params,
                                rapidjson::MemoryPoolAllocator<>& a) override;
    virtual std::shared_ptr<ProgPowJob> createJob() const = 0;
};  

#endif