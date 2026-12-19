#pragma once

#include <cstdint>
#include <string>

// 业务错误码，用于 Service 与 Controller 之间传递结果。
enum class BusinessCode : int32_t
{
    OK = 0,
    INVALID_PARAM = 1001,
    UNAUTHORIZED = 1002,
    FORBIDDEN = 1003,
    NOT_FOUND = 1004,
    CONFLICT = 1005,
    INVALID_STATUS = 1006
};

// 通用业务错误信息。
struct BusinessError
{
    BusinessCode code = BusinessCode::OK;
    std::string message;
};

// 需要返回数据的 Service 方法使用该结果。
template <class T>
struct BusinessResult
{
    bool success = false;
    T data{};
    BusinessError error;
};

// 只需要返回成功或失败的 Service 方法使用该结果。
struct OperationResult
{
    bool success = false;
    BusinessError error;
};
