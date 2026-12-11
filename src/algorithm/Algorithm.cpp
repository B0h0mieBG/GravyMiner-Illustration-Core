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

#include "algorithm/Algorithm.h"
#include <string>
#include <cstring>

// Hide AlgoData.
namespace {
class AlgoData{
public:
    AlgoData() = delete;
    constexpr AlgoData (const char* n, const char* al, Algorithm::Id id):
        name(n),
        alternativeName(al),
        id(id)
    {}

    const char* name;
    const char* alternativeName; // nullptr if no alias
    Algorithm::Id id;
};

constexpr AlgoData algorithms[] = {
    {"meraki", "progpow_telestai", Algorithm::meraki},
};

constexpr size_t ALGO_COUNT = sizeof(algorithms)/sizeof(algorithms[0]);
}

const char* Algorithm::name(Id id){
    for (size_t i = 0; i<ALGO_COUNT; ++i){
        if (algorithms[i].id == id){
            return algorithms[i].name;
        }
    }
    return "invalid";
}

const char* Algorithm::alternativeName(Id id){
    for (size_t i = 0; i<ALGO_COUNT; i++){
        if (algorithms[i].id==id){
            return algorithms[i].alternativeName;
        }
    }
    return nullptr;
}

Algorithm::Id Algorithm::parse(const char* name){
    if (!name || name[0] == '\0'){
        return invalid;
    }

    for (size_t i = 0; i<ALGO_COUNT; ++i){
        // check primary name
        if (strcmp(name, algorithms[i].name) == 0){
            return algorithms[i].id;
        }
        if (algorithms[i].alternativeName && strcmp(name, algorithms[i].alternativeName)==0){
            return algorithms[i].id;
        }
    }
    
    return invalid;
}
