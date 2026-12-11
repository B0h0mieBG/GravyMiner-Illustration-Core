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


#include "Convert.h"
#include "3rdparty/rapidjson/document.h"
#include "error/ErrorHandler.h"
#include <random>

namespace {
    int hexValue(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1; // Invalid hex character
    }

    constexpr char hexChars[] = "0123456789abcdef";
}

int Convert::fromHex (Buffer &buf, const char *in, size_t size) {
    buf.clear();
    buf.reserve(size / 2);

    if (in == nullptr || size == 0) {
        return static_cast<int>(GENERAL_ERR::CONVERT_E);
    }
    if (size >= 2 && in[0] == '0' && (in[1] == 'x' || in[1] == 'X')){
        in   += 2;
        size -= 2;
    }

    if (size == 0 || size % 2 != 0) {
        return static_cast<int>(GENERAL_ERR::CONVERT_E);
    }

    for (size_t i = 0; i < size; i += 2){
        const int high = hexValue(in[i]);
        const int low  = hexValue(in[i + 1]);
        if (high < 0 || low < 0){
            buf.clear();                                  // never leave half data
            return static_cast<int>(GENERAL_ERR::CONVERT_E);
        }
        buf.push_back(static_cast<uint8_t>((high << 4) | low));
    }
    return 0;
}

int Convert::fromHex (Buffer &buf, const rapidjson::Value &value) {
    if (!value.IsString()) {
        return static_cast<int>(GENERAL_ERR::CONVERT_E);
    }
    const char *in = value.GetString();
    size_t size = value.GetStringLength();
    return fromHex(buf, in, size);
}

int Convert::toHex (std::string &buf, const uint8_t *bin, size_t bin_len) {
    buf.clear();
    buf.reserve(bin_len * 2);

    if (bin == nullptr || bin_len == 0) {
        return static_cast<int>(GENERAL_ERR::CONVERT_E);
    }
    buf.resize(bin_len *2);

    for (size_t i = 0; i < bin_len; ++i) {
        buf[2 * i]     = hexChars[bin[i] >> 4]; // high 4 bits
        buf[2 * i + 1] = hexChars[bin[i] & 0x0F]; // low 4 bits
    }
    return 0;
}