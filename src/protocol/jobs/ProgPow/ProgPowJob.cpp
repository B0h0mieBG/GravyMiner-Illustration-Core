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

#include "ProgPowJob.h"
#include "error/ErrorHandler.h"

void ProgPowJob::setHeader(const Buffer& header){
    m_header = header;
}

void ProgPowJob::setSeed(const Buffer& seed){
    m_seed = seed;
}

void ProgPowJob::setBlockBit(uint32_t bit){
    m_blockBits = bit;
}

uint32_t ProgPowJob::getBlockBit() const{
    return m_blockBits;
};

uint64_t ProgPowJob::getEpoch() const{
    return m_epoch;
};

const Buffer& ProgPowJob::getBlockHeader() const{
    return m_header;
};

const Buffer& ProgPowJob::getBlockSeed() const{
    return m_seed;
};

const Buffer& ProgPowJob::getBlockTarget() const{
    return m_blockTarget;
};

uint32_t ProgPowJob::getPeriod() const {
    return period();
}

int ProgPowJob::isValid() const{
    if (getHeight() == 0 || getJobID().empty() || getTarget().empty()) return static_cast<int>(PROTOCOL_ERR::JOB_STRUC_E);
    if (getBlockHeader().size() != 32 || getBlockSeed().size() != 32) return static_cast<int>(PROTOCOL_ERR::JOB_STRUC_E);
    return 0;
}

int ProgPowJob::build() {
    auto x = isValid();
    if (x<0) return x;
    
    m_epoch = getHeight()/epochLength(); // epoch = height/length
    m_blockTarget.assign(32, 0); // expend to 32 bits

    const auto exp = m_blockBits >> 24; // shift by 24 bits
    const auto mastissa = m_blockBits & 0x00FFFFFF;
    const auto pos = 32 - static_cast<int> (exp);

    if (pos <0 || pos +2 >31){
        return static_cast<int>(PROTOCOL_ERR::JOB_BU_E);
    }

    m_blockTarget[pos] = (mastissa >> 16) & 0xFF;
    m_blockTarget[pos+1] = (mastissa >> 8) & 0xFF;
    m_blockTarget[pos+2] = (mastissa) & 0xFF;
    return 0;
}