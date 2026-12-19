/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "FileService.h"
#include "dao/file/FileDAO.h"
#include "domain/query/file/FileKeyQuery.h"
#include "FastDfsClient.h"
#include "NacosClient.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"
#include <charconv>
#include <cctype>
#include <limits>
#include <set>

namespace
{
constexpr std::uint64_t MAX_FILE_SIZE = 20ULL * 1024ULL * 1024ULL;

const std::set<std::string>& allowedFileTypes()
{
    static const std::set<std::string> types{
        "jpg", "jpeg", "png", "webp", "pdf"
    };
    return types;
}

std::string normalizedFileName(const std::string& originalFileName)
{
    auto fileName = originalFileName;
    const auto separator = fileName.find_last_of("/\\");
    if (separator != std::string::npos)
    {
        fileName = fileName.substr(separator + 1);
    }

    for (char& character : fileName)
    {
        const auto value = static_cast<unsigned char>(character);
        if (value < 32 || value == 127)
        {
            character = '_';
        }
    }
    return fileName;
}

std::string normalizedFileType(const std::string& fileName)
{
    const auto dotPosition = fileName.find_last_of('.');
    if (dotPosition == std::string::npos ||
        dotPosition == 0 ||
        dotPosition + 1 >= fileName.size())
    {
        return {};
    }

    auto fileType = fileName.substr(dotPosition + 1);
    for (char& character : fileType)
    {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character))
        );
    }
    return fileType;
}

bool parseCreatorId(const std::string& value, std::int64_t& creatorId)
{
    if (value.empty())
    {
        return false;
    }

    std::uint64_t parsedId = 0;
    const auto result = std::from_chars(
        value.data(),
        value.data() + value.size(),
        parsedId
    );
    if (result.ec != std::errc() ||
        result.ptr != value.data() + value.size() ||
        parsedId == 0 ||
        parsedId > static_cast<std::uint64_t>(
            std::numeric_limits<std::int64_t>::max()))
    {
        return false;
    }

    creatorId = static_cast<std::int64_t>(parsedId);
    return true;
}
}

FileDTO::Wrapper FileService::uploadFile(
    const oatpp::String& content,
    const std::string& originalFileName,
    std::uint32_t folderType,
    const PayloadDTO& payload)
{
    if (!content || content->empty())
    {
        return nullptr;
    }

    if (folderType != 1 && folderType != 2)
    {
        return nullptr;
    }

    const auto fileSize = static_cast<std::uint64_t>(content->size());
    if (fileSize > MAX_FILE_SIZE ||
        fileSize > static_cast<std::uint64_t>(
            std::numeric_limits<int>::max()))
    {
        return nullptr;
    }

    const auto fileName = normalizedFileName(originalFileName);
    if (fileName.empty() || fileName.size() > 100)
    {
        return nullptr;
    }

    const auto fileType = normalizedFileType(fileName);
    if (fileType.empty() ||
        fileType.size() > 50 ||
        allowedFileTypes().count(fileType) == 0)
    {
        return nullptr;
    }

    ZO_CREATE_DFS_CLIENT(dfs);
    const auto fileKey = dfs.uploadFile(
        content->data(),
        static_cast<std::size_t>(fileSize),
        fileType
    );
    if (fileKey.empty())
    {
        return nullptr;
    }

    if (!FileKeyQuery::isValidStorageKey(fileKey))
    {
        dfs.deleteFile(fileKey);
        return nullptr;
    }

    const auto generatedId = SnowFlake::getInstance()->nextId();
    if (generatedId == 0 ||
        generatedId > static_cast<std::uint64_t>(
            std::numeric_limits<std::int64_t>::max()))
    {
        dfs.deleteFile(fileKey);
        return nullptr;
    }

    const auto now = SimpleDateTimeFormat::format();
    FileDO fileData;
    fileData.setFileId(static_cast<std::int64_t>(generatedId));
    fileData.setFolderType(folderType);
    fileData.setFileName(fileName);
    fileData.setFileSize(static_cast<int>(fileSize));
    fileData.setFileKey(fileKey);
    fileData.setFileType(fileType);
    fileData.setCreateTime(now);
    fileData.setUpdateTime(now);

    std::int64_t creatorId = 0;
    if (parseCreatorId(payload.getId(), creatorId))
    {
        fileData.setCreatorId(creatorId);
    }
    if (!payload.getUsername().empty())
    {
        fileData.setCreatorName(payload.getUsername());
    }

    int affectedRows = 0;
    try
    {
        affectedRows = FileDAO().insert(fileData);
    }
    catch (...)
    {
        return nullptr;
    }

    if (affectedRows != 1)
    {
        return nullptr;
    }

    auto result = FileDTO::createShared();
    result->fileId = fileData.getFileId();
    result->folderType = static_cast<v_int32>(fileData.getFolderType());
    result->fileName = fileData.getFileName();
    result->fileSize = static_cast<v_int32>(fileData.getFileSize());
    result->fileKey = fileData.getFileKey();
    result->fileType = fileData.getFileType();
    return result;
}
