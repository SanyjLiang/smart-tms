#include "stdafx.h"
#include "DefaultFileAccessPolicy.h"

#include <algorithm>
#include <string>

bool DefaultFileAccessPolicy::canRead(
    int visibility, // 文件的可见级别：1公开、2登录可见、3私有
    int64_t ownerId, // 文件的上传者/所有者 ID
    const PayloadDTO& payload // 当前请求用户的 JWT 载荷（包含了用户 ID 和角色权限）
) const
{
    // 实现 PUBLIC、AUTHENTICATED、PRIVATE 和角色权限判断。
    if (visibility == 1 || visibility == 2)
    {
        return true;
    }

    try
    {
        if (std::stoll(payload.getId()) == ownerId)
        {
            return true;
        }
    }
    catch (...)
    {
    }

    const auto& authorities = payload.getAuthorities();
    return std::find(
        authorities.begin(),
        authorities.end(),
        "file:manage") != authorities.end();
}
