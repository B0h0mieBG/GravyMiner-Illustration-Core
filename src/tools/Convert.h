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


// Convert from hex to bytes and vice versa.

#ifndef CONVERT_H
#define CONVERT_H

#include "Buffer.h"
#include "3rdparty/rapidjson/fwd.h"

#include <cstddef>
#include <cstdint>
#include <string>

class Convert{
public:
static int fromHex (Buffer &buf, const char *in, size_t size);
static int fromHex (Buffer &buf, const rapidjson::Value &value);

static int toHex (std::string &buf, const uint8_t *bin, size_t bin_len);
static int toHex (std::string &buf, const Buffer &bin) {
    return toHex(buf, bin.data(), bin.size());
};
};
#endif
