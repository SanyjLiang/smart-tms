#pragma once

#include "../DoInclude.h"

// 对应数据库表 t_file
// 负责保存文件元数据以及物理存储的相对键
class FileDO : public BaseDO
{
    // 文件主键
    MYSQL_SYNTHESIZE(int64_t, fileId, FileId);

    // 文件目录分类
    MYSQL_SYNTHESIZE(uint32_t, folderType, FolderType);

    // 原始文件名
    MYSQL_SYNTHESIZE(std::string, fileName, FileName);

    // 文件大小，单位为字节
    MYSQL_SYNTHESIZE(int, fileSize, FileSize);

    // 相对存储键
    // 只保存相对于文件根目录的路径
    MYSQL_SYNTHESIZE(std::string, fileKey, FileKey);

    // 文件类型编码
    MYSQL_SYNTHESIZE(std::string, fileType, FileType);

    // 上传人用户 ID
    MYSQL_SYNTHESIZE(int64_t, creatorId, CreatorId);

    // 上传人名称
    MYSQL_SYNTHESIZE(std::string, creatorName, CreatorName);

    // 文件元数据更新时间
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

    // 文件上传时间
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    FileDO() : BaseDO("t_file")
    {
        // 文件主键
        MYSQL_ADD_FIELD_PK("file_id", "ll", fileId);

        // 文件目录分类
        MYSQL_ADD_FIELD("folder_type", "ui", folderType);

        // 文件显示名称允许为空
        MYSQL_ADD_FIELD_NULLABLE("file_name", "s", fileName, true);

        // 文件大小允许为空
        MYSQL_ADD_FIELD_NULLABLE("file_size", "i", fileSize, true);

        // 相对文件键必须存在并保持唯一
        MYSQL_ADD_FIELD("file_key", "s", fileKey);

        // 文件类型编码必须存在
        MYSQL_ADD_FIELD("file_type", "s", fileType);

        // 上传人信息允许为空
        MYSQL_ADD_FIELD_NULLABLE("creator_id", "ll", creatorId, true);
        MYSQL_ADD_FIELD_NULLABLE("creator_name", "s", creatorName, true);

        // 时间字段
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<FileDO> PtrFileDO;
