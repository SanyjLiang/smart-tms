#include "stdafx.h"
#include "LocalFileStorage.h"

#include "oatpp/core/data/stream/FileStream.hpp"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

LocalFileStorage::LocalFileStorage(const std::string& rootPath)
    : rootPath(rootPath)
{
    fs::create_directories(this->rootPath);
}

std::string LocalFileStorage::resolvePath(const std::string& fileKey) const
{
    // 规范化路径，阻止 .. 和绝对路径逃逸。
    if (fileKey.empty() || fs::path(fileKey).is_absolute())
    {
        return "";
    }

    const fs::path root = fs::weakly_canonical(rootPath);
    const fs::path target = fs::weakly_canonical(root / fileKey);
    const std::string rootText = root.string();
    const std::string targetText = target.string();
    std::string rootPrefix = rootText;

    if (!rootPrefix.empty() &&
        rootPrefix.back() != '/' &&
        rootPrefix.back() != '\\')
    {
        rootPrefix.push_back(static_cast<char>(fs::path::preferred_separator));
    }

    if (targetText == rootText ||
        targetText.rfind(rootPrefix, 0) != 0)
    {
        return "";
    }

    return targetText;
}


OperationResult LocalFileStorage::save(
    const std::string& fileKey,
    const std::shared_ptr<oatpp::data::resource::Resource>& resource)
{
    // 校验安全路径并写入本地磁盘。
    OperationResult result;
    const std::string path = resolvePath(fileKey);
    if (path.empty() || !resource)
    {
        result.error = { BusinessCode::INVALID_PARAM, "文件路径或文件资源无效。" };
        return result;
    }

    const auto data = resource->getInMemoryData();
    if (!data)
    {
        result.error = { BusinessCode::FILE_STORAGE_ERROR, "文件数据不在内存中。" };
        return result;
    }

    fs::create_directories(fs::path(path).parent_path());
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output)
    {
        result.error = { BusinessCode::FILE_STORAGE_ERROR, "无法创建本地文件。" };
        return result;
    }

    output.write(data->data(), data->size());
    output.close();
    if (!output)
    {
        result.error = { BusinessCode::FILE_STORAGE_ERROR, "本地文件写入失败。" };
        return result;
    }

    result.success = true;
    return result;
}

BusinessResult<std::shared_ptr<oatpp::data::stream::InputStream>> LocalFileStorage::open(
    const std::string& fileKey)
{
    // 校验安全路径并打开下载流。
    BusinessResult<std::shared_ptr<oatpp::data::stream::InputStream>> result;
    const std::string path = resolvePath(fileKey);

    if (path.empty() || !fs::exists(path))
    {
        result.error = { BusinessCode::NOT_FOUND, "物理文件不存在。" };
        return result;
    }

    result.success = true;
    result.data = std::make_shared<oatpp::data::stream::FileInputStream>(
        path.c_str());
    return result;
}

OperationResult LocalFileStorage::remove(const std::string& fileKey)
{
    // 删除本地物理文件。
    OperationResult result;
    const std::string path = resolvePath(fileKey);
    if (path.empty())
    {
        result.error = { BusinessCode::INVALID_PARAM, "文件路径无效。" };
        return result;
    }

    std::error_code errorCode;
    fs::remove(path, errorCode);
    if (errorCode)
    {
        result.error = { BusinessCode::FILE_STORAGE_ERROR, errorCode.message() };
        return result;
    }

    result.success = true;
    return result;
}

bool LocalFileStorage::exists(const std::string& fileKey)
{
    // 检查物理文件是否存在。
    const std::string path = resolvePath(fileKey);
    return !path.empty() && fs::exists(path);
}
