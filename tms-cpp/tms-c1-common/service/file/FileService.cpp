#include "stdafx.h"
#include "FileService.h"
#include "../../dao/file/FileDAO.h"
#include "NacosClient.h"
#include "FastDfsClient.h"
#include "id/SnowFlake.h"

#include <cctype>
#include <string>

namespace
{
    // Lower case extension of the file name, empty when the name has none
    std::string fileExtension(const std::string& fileName)
    {
        const auto dot = fileName.find_last_of('.');
        if (dot == std::string::npos || dot == 0 || dot + 1 >= fileName.size())
        {
            return "";
        }
        std::string extension = fileName.substr(dot + 1);
        for (auto& one : extension)
        {
            one = static_cast<char>(std::tolower(static_cast<unsigned char>(one)));
        }
        return extension;
    }
}

// Upload a file: generate the id, store it in FastDFS, save the metadata
FileInfoDTO::Wrapper FileService::uploadFile(const FileUploadDTO::Wrapper& upload,
                                             const std::string& fileName,
                                             long long creatorId,
                                             const std::string& creatorName)
{
    // 1. Snowflake id of the file record
    long long fileId = (long long)SnowFlake::getInstance()->nextId();

    // 2. File binary and its type, the type comes from the file name extension
    const char* buff = upload->file->data();
    size_t size = upload->file->size();
    std::string fileType = fileExtension(fileName);
    if (fileType.empty())
    {
        fileType = "unknown";
    }

    // 3. Upload to FastDFS, the returned file key is stored in the database
    ZO_CREATE_DFS_CLIENT(dfs);
    std::string fileKey = dfs.uploadFile(buff, size, fileType);

    // 4. Save the metadata
    FileDO fdo;
    fdo.setFileId(fileId);
    fdo.setFolderType(upload->folderType.getValue(1));
    fdo.setFileName(fileName);
    fdo.setFileSize((int)size);
    fdo.setFileKey(fileKey);
    fdo.setFileType(fileType);
    fdo.setCreatorId(creatorId);
    fdo.setCreatorName(creatorName);
    FileDAO dao;
    dao.insertFile(fdo);

    // 5. Build the response
    auto dto = FileInfoDTO::createShared();
    ZO_STAR_DOMAIN_DO_TO_DTO(dto, fdo, fileId, FileId, fileKey, FileKey, fileName, FileName,
        fileSize, FileSize, fileType, FileType, folderType, FolderType);
    return dto;
}

// Query the access url by the file key (nginx prefix + file key)
std::string FileService::getFileUrl(const std::string& fileKey)
{
    FileDAO dao;
    FileDO file = dao.selectByKey(fileKey);
    if (!file.getFileIdPtr())
    {
        return "";
    }

    ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
    return urlPrefix + file.getFileKey();
}

// Download by the file key: fetch it from FastDFS to a local path
std::string FileService::downloadFile(const std::string& fileKey, std::string& fileName)
{
    FileDAO dao;
    FileDO file = dao.selectByKey(fileKey);
    if (!file.getFileIdPtr())
    {
        return "";
    }
    fileName = file.getFileName();

    ZO_CREATE_DFS_CLIENT(dfs);
    std::string saveDir = "public/static/file";
    return dfs.downloadFile(file.getFileKey(), &saveDir);
}
