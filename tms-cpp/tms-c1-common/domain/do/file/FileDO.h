#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: azhe
 @Date: 2026/11/25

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
#ifndef _FILEDO_H_
#define _FILEDO_H_

#include "../DoInclude.h"
#include <cstdint>

// 对应数据表 t_file
class FileDO : public BaseDO {
    // 主键ID
    MYSQL_SYNTHESIZE(int64_t, fileId, FileId);
    // 文件夹类型 1通用 2货主相关
    MYSQL_SYNTHESIZE(int, folderType, FolderType);
    // 文件名称
    MYSQL_SYNTHESIZE(string, fileName, FileName);
    // 文件大小
    MYSQL_SYNTHESIZE(int, fileSize, FileSize);
    // 文件key，用于下载
    MYSQL_SYNTHESIZE(string, fileKey, FileKey);
    // 文件类型
    MYSQL_SYNTHESIZE(string, fileType, FileType);
    // 创建人（上传人）
    MYSQL_SYNTHESIZE(int64_t, creatorId, CreatorId);
    // 创建人姓名
    MYSQL_SYNTHESIZE(string, creatorName, CreatorName);
    // 上次更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
    FileDO() : BaseDO("t_file") {
        MYSQL_ADD_FIELD_PK("file_id", "ll", fileId);
        MYSQL_ADD_FIELD("folder_type", "i", folderType);
        MYSQL_ADD_FIELD_NULLABLE("file_name", "s", fileName, true);
        MYSQL_ADD_FIELD_NULLABLE("file_size", "i", fileSize, true);
        MYSQL_ADD_FIELD("file_key", "s", fileKey);
        MYSQL_ADD_FIELD("file_type", "s", fileType);
        MYSQL_ADD_FIELD_NULLABLE("creator_id", "ll", creatorId, true);
        MYSQL_ADD_FIELD_NULLABLE("creator_name", "s", creatorName, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<FileDO> PtrFileDO;

#endif // !_FILEDO_H_
