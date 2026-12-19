#pragma once

#include "service/file/FileAccessPolicy.h"

// 默认文件访问策略
class DefaultFileAccessPolicy : public FileAccessPolicy
{
public:
    // 公开和登录可见文件允许认证用户读取
    // 私有文件仅允许所有者或文件管理员读取
    bool canRead(
        int visibility,
        int64_t ownerId,
        const PayloadDTO& payload) const override;
};
