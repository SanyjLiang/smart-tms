#pragma once

#include <cstdint>
#include <string>

// 文件业务错误码
enum class BusinessCode : int32_t
{
    // 操作成功
    OK = 0,

    // 请求参数错误
    INVALID_PARAM = 1001,

    // 用户未登录或身份无效
    UNAUTHORIZED = 1002,

    // 当前用户没有操作权限
    FORBIDDEN = 1003,

    // 数据不存在
    NOT_FOUND = 1004,

    // 数据冲突
    CONFLICT = 1005,

    // 当前状态不允许操作
    INVALID_STATUS = 1006,

    // 文件超过大小限制
    FILE_TOO_LARGE = 2001,

    // 文件类型不允许
    FILE_TYPE_NOT_ALLOWED = 2002,

    // 文件存储失败
    FILE_STORAGE_ERROR = 2003,

    // 文件访问被拒绝
    FILE_ACCESS_DENIED = 2004
};

// 通用业务错误信息
struct BusinessError
{
    // 错误码
    BusinessCode code = BusinessCode::OK;

    // 错误提示
    std::string message;
};

// 带返回数据的业务结果
template <class T>
struct BusinessResult
{
    // 操作是否成功
    bool success = false;

    // 成功时返回的数据
    T data{};

    // 失败时的错误信息
    BusinessError error;
};

// 只表示成功或失败的业务结果
struct OperationResult
{
    // 操作是否成功
    bool success = false;

    // 失败时的错误信息
    BusinessError error;
};
