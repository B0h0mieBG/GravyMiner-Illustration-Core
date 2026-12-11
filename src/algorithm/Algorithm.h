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

#ifndef ALGORITHM_H
#define ALGORITHM_H

#include <cstdint>
#include <string>

class AlgoData;
class Algorithm{
public:
    Algorithm() = delete;

    // ── Algorithm ID ──────────────────────────────────────────────────────────
    // Encoded as uint32_t — each byte carries meaning:
    //   byte 3 (MSB): family        e.g. 0x6d = 'm' = ProgPoW family
    //   byte 2:       epoch divisor as raw value / 1000
    //   byte 1:       variant
    //   byte 0 (LSB): coin id
    //
    enum Id : uint32_t {
        invalid = 0,
        progpow = 0x6d00000,
        meraki = 0x6d0c0000, // "meraki" Telestei progpow 0.9.4
    };

    // Broad category — used by MasterWorker to decide worker type.
    enum Family : uint32_t {
        unknown = 0,
        progpow = 0x6d000000,
    };

    static const char* name (Id id); // get human readable name
    static const char* alternativeName(Id id);

    // broad family, using to get family from specific algorithm id
    static inline Family family(Id id){
        return static_cast<Family>(id & 0xff000000);
    } 

    // parse pool facing string to algorithm id
    static Id parse(const char* name);
    static inline Id parse(const std::string& name){
        return parse(name.data());
    };

    static inline bool isValid(Id id) {
        return id != invalid;
    }

    static inline bool isProgPow(Id id){
        return family(id) == progpow;
    }
};

#endif