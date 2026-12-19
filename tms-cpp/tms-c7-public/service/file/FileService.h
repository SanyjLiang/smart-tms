#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/23

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _FILE_SERVICE_H_
#define _FILE_SERVICE_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/file/FileUploadResultVO.h"
#include "domain/dto/PayloadDTO.h"

#include <cstddef>
#include <stdexcept>
#include <string>

// 文件处理服务，基于 FastDFS 存储并提供上传、地址查询与下载能力
class FileService
{
public:
    static constexpr std::size_t MAX_UPLOAD_BYTES = 20 * 1024 * 1024;

    struct StorageError : std::runtime_error
    {
        using std::runtime_error::runtime_error;
    };

    struct Download
    {
        std::string filename;
        oatpp::String content;
    };

    // 上传文件到 FastDFS 并写入 t_file 元数据
    FileUploadResultVO::Wrapper uploadFile(
        const oatpp::String& file,
        const std::string& filename,
        int folderType,
        const PayloadDTO& payload);

    // 根据 fileKey 查询 FastDFS Nginx 访问地址
    StringJsonVO::Wrapper queryFileUrl(const std::string& fileKey);

    // 根据 fileKey 从 FastDFS Nginx 拉取文件内容用于流式响应
    Download downloadFile(const std::string& fileKey);
};

#endif // !_FILE_SERVICE_H_
