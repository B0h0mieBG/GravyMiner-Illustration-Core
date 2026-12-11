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

#ifndef COLOR_H
#define COLOR_H

enum class Color{
    None,
    Green,
    Yellow,
    Red,
    Blue
};

class ColorText{
public:
ColorText() = delete;

static const char* toTxt(Color color){
    switch (color){
        case Color::None:   return "\x1b[37m";
        case Color::Green:  return "\x1b[30;42m";
        case Color::Yellow: return "\x1b[30;43m";
        case Color::Red:    return "\x1b[30;41m";
        case Color::Blue:   return "\x1b[30;44m";
        default:            return "\x1b[37m";
    }
};

static const char* reset() {
    return "\x1b[0m";
};

};

#endif