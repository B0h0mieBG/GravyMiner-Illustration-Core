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

#include "json/Json.h"
#include "error/ErrorHandler.h"
#include "3rdparty/rapidjson/document.h"

#include <cstdint>

namespace{
const rapidjson::Value kNULL{};   // shared JSON null for failed lookups; lives for the whole program

class JsonInternal{
public:
    // nullptr if val is not an object or the key is missing.
    // the typed getters below treat null as not found themselves.
    static const rapidjson::Value* find(const rapidjson::Value& val, const char* key){
        if (key == nullptr || !val.IsObject()){
            return nullptr;
        }
        auto i = val.FindMember(key);
        return i != val.MemberEnd() ? &i->value : nullptr;
    }

    static rapidjson::Document create(const char* method, int id, const rapidjson::Value& param){
        using namespace rapidjson;
        Document doc(kObjectType);
        auto& a = doc.GetAllocator();

        doc.AddMember("id", id, a);
        doc.AddMember("jsonrpc", "2.0", a);
        doc.AddMember("method", Value(method, a), a);
        doc.AddMember("params", Value(param, a), a);

        return doc;
    }
};

} // namespace

rapidjson::Document Json::create(const char* method, int id){
    return JsonInternal::create(method, id, rapidjson::Value(rapidjson::kArrayType));
}

rapidjson::Document Json::create(const char* method, int id, const rapidjson::Value& param){
    return JsonInternal::create(method, id, param);
}

int Json::getChar(const rapidjson::Value& val, const char* key, const char*& result){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v || v->IsNull()) return toInt(JSON_ERR::NOT_FOUND);
    if (!v->IsString()) return toInt(JSON_ERR::CONVERT_E);
    result = v->GetString();
    return 0;
}

int Json::getBool(const rapidjson::Value& val, const char* key, bool& result){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v || v->IsNull()) return toInt(JSON_ERR::NOT_FOUND);
    if (!v->IsBool()) return toInt(JSON_ERR::CONVERT_E);
    result = v->GetBool();
    return 0;
}

int Json::getInt(const rapidjson::Value& val, const char* key, int& result){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v || v->IsNull()) return toInt(JSON_ERR::NOT_FOUND);
    if (!v->IsInt()) return toInt(JSON_ERR::CONVERT_E);   // also catches too big, negative-for-uint, decimals
    result = v->GetInt();
    return 0;
}

int Json::getUint(const rapidjson::Value& val, const char* key, unsigned& result){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v || v->IsNull()) return toInt(JSON_ERR::NOT_FOUND);
    if (!v->IsUint()) return toInt(JSON_ERR::CONVERT_E);
    result = v->GetUint();
    return 0;
}

int Json::getUint64(const rapidjson::Value& val, const char* key, uint64_t& result){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v || v->IsNull()) return toInt(JSON_ERR::NOT_FOUND);
    if (!v->IsUint64()) return toInt(JSON_ERR::CONVERT_E);
    result = v->GetUint64();
    return 0;
}

int Json::getDouble(const rapidjson::Value& val, const char* key, double& result){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v || v->IsNull()) return toInt(JSON_ERR::NOT_FOUND);
    if (!v->IsNumber()) return toInt(JSON_ERR::CONVERT_E);
    result = v->GetDouble();
    return 0;
}

const rapidjson::Value& Json::getArray(const rapidjson::Value& val, const char* key, int& err){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v){
        err = toInt(JSON_ERR::NOT_FOUND);
        return kNULL;
    }
    if (!v->IsArray()){
        err = toInt(JSON_ERR::CONVERT_E);
        return kNULL;
    }
    err = 0;
    return *v;
}

const rapidjson::Value& Json::getValue(const rapidjson::Value& val, const char* key, int& err){
    const rapidjson::Value* v = JsonInternal::find(val, key);
    if (!v){
        err = toInt(JSON_ERR::NOT_FOUND);
        return kNULL;
    }
    err = 0;          // found, even if the value is JSON null (e.g. "error": null)
    return *v;
}

int Json::toJson(const char* text, rapidjson::Value& result){
    if (text == nullptr){
        result.SetNull();
        return toInt(JSON_ERR::CONVERT_E);
    }
    result.SetString(rapidjson::StringRef(text));   // no copy: see the comment in Json.h
    return 0;
}