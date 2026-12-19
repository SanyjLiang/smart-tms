/*
 Copyright Zero One Star. All rights reserved.

 @Author: Fengyue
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
#include "FileDAO.h"

namespace
{
    class FileMapper : public Mapper<PtrFileDO>
    {
    public:
        PtrFileDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<FileDO>();
            data->setFileId(rs->getUInt64("file_id"));
            data->setFolderType(rs->getInt("folder_type"));
            data->setFileName(rs->getString("file_name"));
            data->setFileSize(rs->getInt("file_size"));
            data->setFileKey(rs->getString("file_key"));
            data->setFileType(rs->getString("file_type"));
            data->setCreatorId(rs->getInt64("creator_id"));
            data->setCreatorName(rs->getString("creator_name"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

PtrFileDO FileDAO::queryByFileKey(const std::string& fileKey)
{
    const std::string sql = "SELECT file_id,folder_type,file_name,file_size,file_key,file_type,creator_id,creator_name,create_time,update_time "
                            "FROM t_file WHERE file_key=? LIMIT 1";
    return sqlSession->executeQueryOne<PtrFileDO>(sql, FileMapper(), "%s", fileKey);
}
