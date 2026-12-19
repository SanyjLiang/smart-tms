#pragma once

#include "service/common/BusinessResult.h"
#include "oatpp/core/data/resource/Resource.hpp"
#include "oatpp/core/data/stream/Stream.hpp"

#include <memory>
#include <string>

// 文件物理存储接口
// 隔离业务逻辑和具体存储实现
class FileStorage
{
public:
    virtual ~FileStorage() = default;

    // 按相对文件键保存上传文件
    virtual OperationResult save(
        const std::string& fileKey,
        const std::shared_ptr<oatpp::data::resource::Resource>& resource) = 0;

    // 根据相对文件键打开下载流
    virtual BusinessResult<std::shared_ptr<oatpp::data::stream::InputStream>> open(
        const std::string& fileKey) = 0;

    // 删除物理文件
    virtual OperationResult remove(
        const std::string& fileKey) = 0;

    // 检查物理文件是否存在
    virtual bool exists(
        const std::string& fileKey) = 0;
};
