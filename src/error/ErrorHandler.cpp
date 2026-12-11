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

#include "error/ErrorHandler.h"
#include "3rdparty/uv/uv.h"

#include <string>
#include <map>

// Private to ErrorHandler, static class can't use PIMPL
namespace{
template <typename Enum> const char* findError(const std::map<Enum, const char*> &err, int code)
{
    auto it = err.find(static_cast<Enum>(code));
    return it != err.end() ? it->second :nullptr;
}
}

const std::map<POOL_ERR, const char*> ErrorHandler::poolErr{
    {POOL_ERR::EOF_E, "End of line"},
    {POOL_ERR::C_RESET_E, "Connection Reset by Peer"},
    {POOL_ERR::HOST_E, "Host Unreachable"},
    {POOL_ERR::PORT_E, "Port Error"},
    {POOL_ERR::TLS_E,  "Can't connect to this port via TLS"},                  // User provided address or port is not TLS enable
    {POOL_ERR::ALGO_E, "Wrong Algorithm"},
    {POOL_ERR::ADDR_E, "Address Error"},
    {POOL_ERR::WALLET_E, "No wallet provided"},
}; 

const std::map<NETWORK_ERR, const char*> ErrorHandler::netErr{
    {NETWORK_ERR::ACCESS_E, "Can't access the website"},
    {NETWORK_ERR::CONNECT_REFUSED_E, "Connection Refused"},
    {NETWORK_ERR::UNREACHABLE_E, "Unreachable"},
    {NETWORK_ERR::TIMEOUT_E, "Connection timeout"},
    {NETWORK_ERR::NOT_FOUND, "Address not found"},
    {NETWORK_ERR::INVAID_E, "Invalid Argumment, try pasting URL"},
    {NETWORK_ERR::DNS_E, "Can't resolve hostname"},
    {NETWORK_ERR::NETWORK_SEND_E, "Send Error"},
    {NETWORK_ERR::NETWORK_PERMISSION_E, "No Network Access Permission"}
};

const std::map<PROTOCOL_ERR, const char*> ErrorHandler::protocalErr{
    {PROTOCOL_ERR::AUTH_E, "Authentication Denied"},
    {PROTOCOL_ERR::DIFFICULTY_E, "Low Difficulty"},
    {PROTOCOL_ERR::SUB_E, "Unable to Subscribe to pool"},
    {PROTOCOL_ERR::DUB_E, "Dublicated Share"},
    {PROTOCOL_ERR::STALE, "Stale Share"},
    {PROTOCOL_ERR::JOB_E, "Job Error"},
    {PROTOCOL_ERR::OTHER_E, "Unknown Protocol Error"},
    {PROTOCOL_ERR::JOB_STRUC_E, "Invalid Job Structure"},
    {PROTOCOL_ERR::JOB_BU_E, "Unable to build Job"}
};

const std::map<BACKEND_ERR, const char*> ErrorHandler::backendErr{
    {BACKEND_ERR::CUDA_E, "CUDA Error"},
    {BACKEND_ERR::HARDWARE_E, "Hardware Error"},
    {BACKEND_ERR::OPENCL_E, "OPENCL Error"},
    {BACKEND_ERR::ROCM_E, "ROCM Error"},
    {BACKEND_ERR::UNKNOWN_E, "Unknown Backend Error"}
};

const std::map<ALGO_ERR, const char*> ErrorHandler::algoErr{
    {ALGO_ERR::NOT_FOUND, "Algorithm not found"},
    {ALGO_ERR::OTHER_E, "Unknown Algorithm"},
    {ALGO_ERR::WRONG_E, "Wrong Algorithm"}    
};

const std::map<FEE_ERR, const char*> ErrorHandler::feeErr{
    {FEE_ERR::DEV_CONNECT_E, "Can't Connect to developer pool"},
    {FEE_ERR::DEV_POOL_E, "Dev Pool unreachable"},
    {FEE_ERR::DEV_NOT_START_E, "Failed to initialized Dev fee"},
    {FEE_ERR::DEV_PORT_E, "Can't connect to Dev pool's port"},
    {FEE_ERR::UNKNOWN, "Unknown Error with developer fee system"},
};

// commented off, might not need to display as this is internal state

const std::map<GENERAL_ERR, const char*> ErrorHandler::generalErr{
//     {GENERAL_ERR::BUFFER_E, "Buffer overflow"},
//     {GENERAL_ERR::CONTROLLER_E, "Controller not setup"},
//     {GENERAL_ERR::BACKEND_E, "Backend not setup"},
//     {GENERAL_ERR::DISPLAY_E, "Unable to display"},
    {GENERAL_ERR::TIMER_E, "Fatal Timer Error"},
//     {GENERAL_ERR::TIMER_START_E, "Timer already started"},
//     {GENERAL_ERR::TIMER_STOP_E, "Timer already stopped"},
//     {GENERAL_ERR::TIMER_RESUME_E, "Timer already started"},
//     {GENERAL_ERR::TIMER_PAUSE_E, "Timer already stopped"},
//     {GENERAL_ERR::CONVERT_E,"Convert value failed"},
//     {GENERAL_ERR::HANDLE_E, "Handle error"},
    {GENERAL_ERR::UNKNOWN, "Unknown error"},
    {GENERAL_ERR::UV_OTHER_E, "Unknown UV error"},
};

const std::map<JSON_ERR, const char*> ErrorHandler::jsonErr{
    {JSON_ERR::INTERNAL_ERROR_E, "Internal Json error"},
    {JSON_ERR::INVALID_PARAMS_E, "Invalid json param"},
    {JSON_ERR::INVALID_REQUEST_E, "Invalid json request"},
    {JSON_ERR::METHOD_NOT_FOUND_E, "Json method not found"},
    {JSON_ERR::PARSE_E, "Json parse error"}
};

const char* ErrorHandler::getErrStr(int i) // if no word is found return number for developer comparison
{
    if (const char* s = findError(generalErr, i))  return s;
    if (const char* s = findError(poolErr, i))     return s;
    if (const char* s = findError(netErr, i))      return s;
    if (const char* s = findError(protocalErr, i)) return s;
    if (const char* s = findError(backendErr, i))  return s;
    if (const char* s = findError(algoErr, i))     return s;
    if (const char* s = findError(feeErr, i))      return s;
    if (const char* s = findError(jsonErr, i))     return s;
    // Fixed string: a pointer to a local std::string would dangle after return.
    // The Logger prints the code number next to this text.
    return "Fatal Error"; // Just notice the user it is critical
}

// Convert uv error to gravy error first
int ErrorHandler::UVtoErrCode(int err)
{
    switch (err){
        case UV_EACCES: return static_cast<int>(NETWORK_ERR::ACCESS_E);
        case UV_EADDRNOTAVAIL: return static_cast<int>(NETWORK_ERR::UNREACHABLE_E);
        case UV_ENETUNREACH: return static_cast<int>(NETWORK_ERR::UNREACHABLE_E);
        case UV_EHOSTUNREACH: return static_cast<int>(POOL_ERR::HOST_E);
        case UV_ECONNREFUSED: return static_cast<int>(NETWORK_ERR::CONNECT_REFUSED_E);
        case UV_ETIMEDOUT: return static_cast<int>(NETWORK_ERR::TIMEOUT_E);
        case UV_EDESTADDRREQ: return static_cast<int>(NETWORK_ERR::NOT_FOUND);
        case UV_EINVAL: return static_cast<int>(NETWORK_ERR::INVAID_E);

        case UV_EAI_NODATA:
        case UV_EAI_AGAIN:
        case UV_EAI_FAIL:
        case UV_EAI_NONAME: return static_cast<int>(NETWORK_ERR::DNS_E);
        
        case UV_ECONNRESET: return static_cast<int>(POOL_ERR::C_RESET_E);
        case UV_EPIPE: return static_cast<int>(POOL_ERR::C_RESET_E);
        case UV_EPERM: return static_cast<int>(NETWORK_ERR::NETWORK_PERMISSION_E);
        case UV_EOF: return static_cast<int>(POOL_ERR::EOF_E);
        
        default: return static_cast<int>(GENERAL_ERR::UV_OTHER_E);
    }
}