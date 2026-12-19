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
#include "FileDAO.h"
#include "FileMapper.h"

PtrFileDO FileDAO::selectById(std::int64_t fileId)
{
    const std::string sql =
        "SELECT file_id, folder_type, file_name, file_size, file_key, "
        "file_type, creator_id, creator_name, update_time, create_time "
        "FROM t_file WHERE file_id = ?";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, fileId);
    return sqlSession->executeQueryOne<PtrFileDO>(
        sql,
        FileMapper(),
        params
    );
}

PtrFileDO FileDAO::selectByFileKey(const std::string& fileKey)
{
    const std::string sql =
        "SELECT file_id, folder_type, file_name, file_size, file_key, "
        "file_type, creator_id, creator_name, update_time, create_time "
        "FROM t_file WHERE file_key = ?";

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, fileKey);
    return sqlSession->executeQueryOne<PtrFileDO>(
        sql,
        FileMapper(),
        params
    );
}
