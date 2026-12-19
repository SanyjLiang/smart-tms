/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
 @Date: 2026/11/28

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
#include "stdafx.h"
#include <cstdint>
#include <string>
#include "FileUploadService.h"
#include "Macros.h"
#include "service/ServiceSupport.h"
#include "dao/common/file/FileDAO.h"
#include "NacosClient.h"
// NacosString.h defines an `isNull` macro, it conflicts with sql::ResultSet::isNull on gcc
#undef isNull
#include "FastDfsClient.h"
#include "id/SnowFlake.h"

FileUploadResultDTO::Wrapper FileUploadService::save(const FileUploadDTO::Wrapper& dto,
    const std::string& fileNameArg, const std::string& content, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || content.empty() || !service_support::resolveActor(payload, actor))
        return nullptr;
    if (!dto->folderType || (dto->folderType.getValue(0) != 1 && dto->folderType.getValue(0) != 2))
        return nullptr;

    // Keep only the base name, never a client supplied path.
    std::string fileName = fileNameArg;
    const size_t slash = fileName.find_last_of("/\\");
    if (slash != std::string::npos)
        fileName = fileName.substr(slash + 1);
    if (fileName.empty() || fileName.size() > 100 ||
        fileName.find_first_of("\r\n") != std::string::npos)
        return nullptr;

    // The extension is used as the FastDFS suffix and as t_file.file_type.
    std::string fileType = "bin";
    const size_t dot = fileName.rfind('.');
    if (dot != std::string::npos && dot + 1 < fileName.size())
    {
        fileType = fileName.substr(dot + 1);
        if (fileType.size() > 50)
            fileType = fileType.substr(0, 50);
    }

    // Upload the binary content first, then insert t_file.
    ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
    std::string fileKey = dfs.uploadFile(content.data(), content.size(), fileType);
    if (fileKey.empty())
        return nullptr;
#ifdef LINUX
    // The Linux FastDFS client returns the remote name without the group.
    // The shared cluster stores files in group1.
    if (fileKey.rfind("group", 0) != 0)
        fileKey = "group1/" + fileKey;
#endif

    const uint64_t fileId = SnowFlake::getInstance()->nextId();
    if (fileId == 0)
        return nullptr;
    const int32_t folderType = dto->folderType.getValue(1);
    const std::string now = service_support::now();

    FileDO file;
    file.setFileId(fileId);
    file.setFolderType(folderType);
    file.setFileName(fileName);
    file.setFileSize(static_cast<int>(content.size()));
    file.setFileKey(fileKey);
    file.setFileType(fileType);
    file.setCreatorId(actor.actorId);
    file.setCreatorName(actor.actualName);
    file.setCreateTime(now);
    file.setUpdateTime(now);

    FileDAO dao;
    if (dao.insert(file) != 1)
    {
        // Compensate the already uploaded file when the database insert fails.
        dfs.deleteFile(fileKey);
        return nullptr;
    }

    auto result = FileUploadResultDTO::createShared();
    result->fileId = fileId;
    result->fileKey = oatpp::String(fileKey);
    result->fileName = oatpp::String(fileName);
    result->fileSize = static_cast<int32_t>(content.size());
    result->fileType = oatpp::String(fileType);
    result->folderType = folderType;
    result->fileUrl = oatpp::String(urlPrefix + fileKey);
    return result;
}
