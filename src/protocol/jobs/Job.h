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

// Pool Job template

#ifndef JOB_H
#define JOB_H

#include <cstdint>
#include <string>
#include <memory>

#include "tools/Buffer.h"
#include "algorithm/Algorithm.h"

class Job{
private:
    std::string m_job_id {}; // identify job by it id
    uint64_t m_height = 0; // pool height
    Buffer m_target {}; // pool target
    bool m_cleanJob = false;

public:
    Job() = default;
    virtual ~Job() = default;

    void setPoolHeight(uint64_t height)             { m_height = height; }
    void setPoolTarget(const Buffer& target)        { m_target = target; }
    void setCleanJob(bool w)                    { m_cleanJob = w; }
    void setJobID(const std::string& id)        { m_job_id = id; }

    uint64_t       getHeight()           const { return m_height; } // pool height
    const Buffer&  getTarget()           const { return m_target; } // pool target
    const std::string&    getJobID()     const { return m_job_id; }
    bool          isCleanJob()           const { return m_cleanJob; }

    virtual int isValid() const = 0; // Check all required fields are present and correct size
    virtual int build() = 0; // build job.
    virtual std::shared_ptr<Job> clone() const = 0; // clone job for share pointer.
    virtual Algorithm::Id algo() const = 0; // identify subclass algorithm, read only
};

#endif