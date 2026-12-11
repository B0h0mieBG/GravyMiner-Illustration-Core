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

// ERRORHANDLER_H
// Errno style error handling. Return int 0 for success, return negative for failure.

#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H

#include <map>
#include <type_traits>

static constexpr const int noErr = 0;

enum class NETWORK_ERR:int{             // -60000 to -70000
    NOT_FOUND = -60000,                 // connect method not found
    CONNECT_REFUSED_E = -61000,
    UNREACHABLE_E = -62000,
    TIMEOUT_E = -63000,
    ACCESS_E = -64000,
    INVAID_E = -65000,
    DNS_E = -66000,
    NETWORK_PERMISSION_E = -67000,
    NETWORK_SEND_E  = -67200,
    NETWORK_BUSY_E = -68000
};

enum class POOL_ERR:int{                // -5000 to -6000, Can be credential
    EOF_E = -5000,
    C_RESET_E = -5100,                  // CONNECTION RESET
    HOST_E = -5200,                     // ADDRESS NOT REACHABLE
    ADDR_E = -5210,                     // Invalid Address
    PORT_E = -5400,
    TLS_E = -5500,                      // TLS ERROR
    ALGO_E = -5600,
    WALLET_E = -5700,                   // No wallet address
};

enum class PROTOCOL_ERR:int{            //-3000 TO -4000
    OTHER_E = -3000,
    JOB_E = -3100,                      // GENERAL JOB ERROR
    DUB_E = -3200,                      // DUBLICATED SHARE
    DIFFICULTY_E = -3300,
    AUTH_E = -3400,                     // NOT AUTHORIZED
    SUB_E = -3500,                      // ERROOR SUBSCRIBE TO POOL
    STALE = -3210,
    JOB_STRUC_E = -3110,                // Job structure
    JOB_BU_E = -3120,                   // Job build
};

enum class BACKEND_ERR:int{               // -100 TO -300
    HARDWARE_E = -100,
    OPENCL_E = -110,
    CUDA_E = -120,
    ROCM_E = -130,
    UNKNOWN_E = -300,
};

enum class ALGO_ERR:int{                  // -400 to -500
    NOT_FOUND = -400,
    WRONG_E = -410,
    OTHER_E = -420
};

enum class FEE_ERR:int{
    UNKNOWN = -40000,
    DEV_CONNECT_E = -41000,
    DEV_POOL_E = -42000,
    DEV_PORT_E = -43000,                    // Port ISSUE
    DEV_NOT_START_E = -45000
};

enum class GENERAL_ERR:int{                 // -1 TO  -50
    UNKNOWN = -50,
    CONTROLLER_E = -45,
    BACKEND_E = -44,
    DISPLAY_E = -10,                        // Unable to display
    BUFFER_E = -20,                         // Buffer overflow
    TIMER_E = -30,                          // Timer General Failure (initialized etc)
    TIMER_START_E = -31,                    // Timer already started
    TIMER_STOP_E = -32,                     // Timer already stopped
    TIMER_RESUME_E = -33,                   // Timer started
    TIMER_PAUSE_E = -34,                    // Timer stopped
    CONVERT_E = -40,                        // Convert failed
    HANDLE_E = -1,                          // handle error
    UV_OTHER_E = -2,                        // other uv error (unknown)
};

enum class JSON_ERR:int{                    // -32000 to -33000
    // Pool Json Error
    PARSE_E = -32700,
    INVALID_REQUEST_E = -32600,
    METHOD_NOT_FOUND_E = -32601,
    INVALID_PARAMS_E = -32602,
    INTERNAL_ERROR_E = -32603,

    // General Json Class Error (-32000 to -32600), No display
    EMPTY_E = -32000,
    NOT_OBJECT = -32100,
    NOT_FOUND = -32200,                      // NOT AN ERROR, use EMEPTY for error
    CONVERT_E = -32300,
};

// Turn all above enum into int
template <typename Enum> constexpr int toInt(Enum err) 
{
    static_assert(std::is_enum_v<Enum>, "take enums only");
    return static_cast<int>(err);
}

class ErrorHandler{
public:
    // map is use to map class to char only
    static const std::map<POOL_ERR, const char*> poolErr;
    static const std::map<PROTOCOL_ERR, const char*> protocalErr;
    static const std::map<ALGO_ERR, const char*> algoErr;
    static const std::map<BACKEND_ERR, const char*> backendErr;
    static const std::map<FEE_ERR, const char*> feeErr;
    static const std::map<GENERAL_ERR, const char*> generalErr;
    static const std::map<NETWORK_ERR, const char*> netErr;
    static const std::map<JSON_ERR, const char*> jsonErr;

    static const char* getErrStr(int err); // string
    static int UVtoErrCode(int err); // uv translation
};

#endif // Error handler