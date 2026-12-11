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

#ifndef MERAKI_JOB_H
#define MERAKI_JOB_H

#include "protocol/jobs/ProgPow/ProgPowJob.h"
#include "algorithm/AlgorithmMeraki.h"

class MerakiJob final: public ProgPowJob {
public:
    Algorithm::Id algo() const override {return Algorithm::Id::meraki;};
    uint32_t epochLength() const override {return AlgorithmMeraki::EPOCH_LENGTH;}
    uint32_t period() const override {return AlgorithmMeraki::period(getHeight());}
    std::shared_ptr<Job> clone() const override {return std::make_shared<MerakiJob>(*this);}
};

#endif