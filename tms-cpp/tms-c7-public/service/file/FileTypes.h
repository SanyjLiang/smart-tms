#pragma once

#include "oatpp/core/Types.hpp"
#include "oatpp/core/data/resource/Resource.hpp"
#include "oatpp/core/data/stream/Stream.hpp"

#include <cstdint>
#include <memory>

// Controller 解析 multipart 后传给 Service 的上传参数
struct FileUploadCommand
{
    // 原始文件名
    oatpp::String fileName;

    // 文件 MIME 类型
    oatpp::String contentType;

    // 文件大小
    // 与数据库 t_file.file_size 保持一致
    int fileSize = 0;

    // 文件目录分类
    // 与数据库 t_file.folder_type 保持一致
    uint32_t folderType = 1;

    // 上传文件资源
    std::shared_ptr<oatpp::data::resource::Resource> resource;
};

// Service 返回给 Controller 的下载信息
struct FileDownloadInfo
{
    // 下载时显示的文件名
    oatpp::String fileName;

    // 下载响应的 MIME 类型
    oatpp::String contentType;

    // 文件输入流
    std::shared_ptr<oatpp::data::stream::InputStream> stream;
};
