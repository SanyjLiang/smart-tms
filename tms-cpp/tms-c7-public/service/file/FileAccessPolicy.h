#pragma once

#include "domain/dto/PayloadDTO.h"

#include <cstdint>

// 文件可见性取值
enum class FileVisibility : int32_t
{
    // 公开文件
    PUBLIC = 1,

    // 登录用户可见
    AUTHENTICATED = 2,

    // 私有文件
    PRIVATE = 3
};

// 文件访问策略接口
class FileAccessPolicy
{
public:
    virtual ~FileAccessPolicy() = default;

    // 判断当前用户是否可以读取文件
    virtual bool canRead(
        int visibility,
        int64_t ownerId,
        const PayloadDTO& payload) const = 0;
};
