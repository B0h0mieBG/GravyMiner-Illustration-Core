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

#ifndef PROGPOWJOB_H
#define PROGPOWJOB_H

#include "tools/Buffer.h"
#include "protocol/jobs/Job.h"
#include <cstdint>

class ProgPowJob: public Job{
private:
    Buffer m_header{};
    Buffer m_seed{};
    Buffer m_blockTarget{}; // avaliable after build
    uint32_t m_blockBits = 0; // input from pool
    uint64_t m_epoch = 0; // server side use as is, avalible after build
public:
    
    ProgPowJob() = default;
    virtual ~ProgPowJob() = default;

    void setHeader(const Buffer& header);
    void setSeed(const Buffer& seed);
    void setBlockBit(uint32_t bit);

    uint32_t getBlockBit() const;
    uint64_t getEpoch() const; // Epoch of each job
    const Buffer& getBlockHeader() const;
    const Buffer& getBlockSeed() const;
    const Buffer& getBlockTarget() const;
    uint32_t getPeriod() const;

    int build() override final;
    int isValid() const override final;
protected:
    virtual uint32_t epochLength() const = 0;
    virtual uint32_t period() const = 0;
};

#endif