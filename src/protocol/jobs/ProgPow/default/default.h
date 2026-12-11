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

#ifndef PROGPOW_JOB_DEFAULT_H
#define PROGPOW_JOB_DEFAULT_H

#include "protocol/jobs/ProgPow/ProgPowJob.h"
#include "algorithm/AlgorimthProgPow.h"

class ProgPowDefaultJob final: public ProgPowJob{
public:
    Algorithm::Id algo() const override {return Algorithm::Id::progpow;};
    uint32_t epochLength() const override {return AlgorithmProgPow::EPOCH_LENGTH;}
    uint32_t period() const override {return AlgorithmProgPow::period(getHeight());}
    std::shared_ptr<Job> clone() const override {return std::make_shared<ProgPowDefaultJob>(*this);}
};

#endif