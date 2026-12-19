#pragma once

#include "service/file/FileStorage.h"

#include <string>

// 本地磁盘文件存储实现
class LocalFileStorage : public FileStorage
{
public:
    // 使用配置的文件根目录创建存储对象
    explicit LocalFileStorage(const std::string& rootPath);

    // 保存文件
    OperationResult save(
        const std::string& fileKey,
        const std::shared_ptr<oatpp::data::resource::Resource>& resource) override;

    // 打开文件输入流
    BusinessResult<std::shared_ptr<oatpp::data::stream::InputStream>> open(
        const std::string& fileKey) override;

    // 删除文件
    OperationResult remove(const std::string& fileKey) override;

    // 检查文件是否存在
    bool exists(const std::string& fileKey) override;

private:
    // 把相对文件键转换为安全的物理路径
    std::string resolvePath(const std::string& fileKey) const;

    // 本地文件根目录
    std::string rootPath;
};
