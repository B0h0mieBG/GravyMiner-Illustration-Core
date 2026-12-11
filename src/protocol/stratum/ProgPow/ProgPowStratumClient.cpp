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

#include "ProgPowStratumClient.h"
#include "tools/Convert.h"
#include "protocol/JobResult.h"
#include "3rdparty/rapidjson/document.h"

#include <cstdio>
#include <string>
#include <cstdlib>

// mining.notify, 7 params:
// [0] job_id      string
// [1] header_hash 32-byte hex
// [2] seed_hash   32-byte hex
// [3] target      32-byte hex (used only if no set_target has arrived)
// [4] clean_jobs  bool
// [5] height      uint
// [6] nbits       hex string, e.g. "1c029fb9"

void ProgPowStratumClient::onNotify(const rapidjson::Value& p) {
if (!p.IsArray() || p.Size() < 7) return;
    if (!p[0].IsString() || !p[1].IsString() || !p[2].IsString() || !p[3].IsString()
        || !p[4].IsBool() || !p[5].IsUint64() || !p[6].IsString()) return;

    // block bits: hex text to number, no exceptions
    const char* bitsText = p[6].GetString();
    char* end = nullptr;
    const unsigned long bits = std::strtoul(bitsText, &end, 16);
    if (end == bitsText || *end != '\0') return;

    Buffer seed, header, notifyTarget;
    auto i = Convert::fromHex(seed, p[2].GetString(), p[2].GetStringLength());
    auto q = Convert::fromHex(header, p[1].GetString(), p[1].GetStringLength());
    if (i < 0 || q < 0) return; // if convert fails, ignore the job. Keep mining the previous one.
    // no error need, although there is error code, don't have to rewire everything in stratum

    // notify target is optional: pools that use set_target may send it empty.
    // only required when no set_target has arrived (checked below).
    const bool haveNotifyTarget = Convert::fromHex(notifyTarget, p[3].GetString(), p[3].GetStringLength()) == 0;

    auto job = createJob();
    job->setJobID(p[0].GetString());
    job->setHeader(header);
    job->setSeed(seed);
    job->setCleanJob(p[4].GetBool());
    job->setPoolHeight(p[5].GetUint64());
    job->setBlockBit(static_cast<uint32_t>(bits));

    // the target from set_target wins over the one in notify
    if (!target().empty()) job->setPoolTarget(target());
    else if (haveNotifyTarget) job->setPoolTarget(notifyTarget);
    else return;                      // no usable target at all: keep mining the previous one

    if (job->build() < 0) return;     // bad job: keep mining the previous one
    publishJob(job);
}

void ProgPowStratumClient::onSetTarget(const rapidjson::Value& p) {
    if (!p.IsArray() || p.Empty() || !p[0].IsString()) return;

    Buffer t;
    auto i = Convert::fromHex(t,p[0]);
    if (i < 0) return; // if convert fails, ignore the target. Keep mining the previous one.
    if (t.size() != 32) return;

    setTarget(t);

    // re-issue the current job with the new target
    if (auto cur = currentJob()) {
        auto copy = cur->clone();
        copy->setPoolTarget(t);
        if (copy->build() == 0) publishJob(copy);
    }
}

void ProgPowStratumClient::buildSubmitParams(const JobResult& result,
                                             rapidjson::Value& params,
                                             rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& a)
{
    const auto& r = static_cast<const ProgPowJobResult&>(result);

    char nonce[19];
    std::snprintf(nonce, sizeof(nonce), "0x%016llx",
                  static_cast<unsigned long long>(r.nonce));

    const std::string worker = user();
    std::string header, mixHash;
    auto i = Convert::toHex(header, r.headerHash);
    auto x = Convert::toHex(mixHash, r.mixHash);
    if (i < 0 || x < 0) return; // if convert fails, ignore the submit. Keep mining the previous one.

    params.PushBack(rapidjson::Value(worker.c_str(), a), a);
    params.PushBack(rapidjson::Value(r.jobId.c_str(), a), a);
    params.PushBack(rapidjson::Value(nonce, a), a);
    params.PushBack(rapidjson::Value(header.c_str(), a), a);
    params.PushBack(rapidjson::Value(mixHash.c_str(), a), a);
}