#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: azhe
 @Date: 2026/11/29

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
#ifndef _FILEDAO_H_
#define _FILEDAO_H_
#include "BaseDAO.h"
#include "../../domain/do/file/FileDO.h"

class FileDAO : public BaseDAO {
public:
    // 插入一条文件记录（file_id 主键由外部用雪花生成好传进来）
    int insertFile(const FileDO& file);
    // 按主键查询
    FileDO selectById(long long fileId);
    // 按 file_key 查询（下载时用）
    FileDO selectByKey(const std::string& fileKey);
};

#endif // !_FILEDAO_H_
