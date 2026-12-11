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

// Standalone Json Converter class
// Getting data from Json message and create json structure for sending

#ifndef JSON_H
#define JSON_H

#include "3rdparty/rapidjson/fwd.h"
#include <cstdint>

class Json
{
public:
    static int getChar(const rapidjson::Value& val, const char* key, const char*& result);
    static int getBool(const rapidjson::Value& val, const char* key, bool& result);
    static int getInt(const rapidjson::Value& val, const char* key, int& result);
    static int getUint(const rapidjson::Value& val, const char* key, unsigned& result);
    static int getUint64(const rapidjson::Value& val, const char* key, uint64_t& result);
    static int getDouble(const rapidjson::Value& val, const char* key, double& result);

    // Return a reference into val (never a copy). On failure a shared null Value is returned
    // and err is set; on success err = 0. getValue returns a present JSON null as found.
    static const rapidjson::Value& getArray(const rapidjson::Value& val, const char* key, int& err);
    static const rapidjson::Value& getValue(const rapidjson::Value& val, const char* key, int& err);

    // Wraps text as a JSON string WITHOUT copying it: the text must outlive result
    // and any document result is added to. Take reference
    static int toJson(const char* text, rapidjson::Value& result);

    // return document, DO NOT MODIFY
    static rapidjson::Document create(const char* method, int id);
    static rapidjson::Document create(const char* method, int id, const rapidjson::Value& params);
};
#endif
