#pragma once
#ifndef C4_COMMON_FILE_DO_H
#define C4_COMMON_FILE_DO_H

#include "../DoInclude.h"
#include <cstdint>

class FileDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, fileId, FileId);
    MYSQL_SYNTHESIZE(std::uint32_t, folderType, FolderType);
    MYSQL_SYNTHESIZE(std::string, fileName, FileName);
    MYSQL_SYNTHESIZE(int, fileSize, FileSize);
    MYSQL_SYNTHESIZE(std::string, fileKey, FileKey);
    MYSQL_SYNTHESIZE(std::string, fileType, FileType);
    MYSQL_SYNTHESIZE(std::int64_t, creatorId, CreatorId);
    MYSQL_SYNTHESIZE(std::string, creatorName, CreatorName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    FileDO() : BaseDO("t_file")
    {
        MYSQL_ADD_FIELD_PK("file_id", "ll", fileId);
        MYSQL_ADD_FIELD_NULLABLE("folder_type", "ui", folderType, false);
        MYSQL_ADD_FIELD_NULLABLE("file_name", "s", fileName, true);
        MYSQL_ADD_FIELD_NULLABLE("file_size", "i", fileSize, true);
        MYSQL_ADD_FIELD_NULLABLE("file_key", "s", fileKey, false);
        MYSQL_ADD_FIELD_NULLABLE("file_type", "s", fileType, false);
        MYSQL_ADD_FIELD_NULLABLE("creator_id", "ll", creatorId, true);
        MYSQL_ADD_FIELD_NULLABLE("creator_name", "s", creatorName, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    FileDO(FileDO&&) = delete;
    FileDO& operator=(FileDO&&) = delete;
};

using PtrFileDO = std::shared_ptr<FileDO>;

#endif // C4_COMMON_FILE_DO_H
