#pragma once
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
#ifndef C4_COMMON_FILE_MAPPER_H
#define C4_COMMON_FILE_MAPPER_H

#include "Mapper.h"
#include "domain/do/pb/FileDO.h"

class FileMapper : public Mapper<PtrFileDO>
{
public:
    PtrFileDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<FileDO>();
        data->setFileId(resultSet->getInt64("file_id"));
        data->setFolderType(resultSet->getUInt("folder_type"));

        if (!resultSet->isNull("file_name"))
        {
            data->setFileName(
                resultSet->getString("file_name").asStdString()
            );
        }

        if (!resultSet->isNull("file_size"))
        {
            data->setFileSize(resultSet->getInt("file_size"));
        }

        data->setFileKey(
            resultSet->getString("file_key").asStdString()
        );
        data->setFileType(
            resultSet->getString("file_type").asStdString()
        );

        if (!resultSet->isNull("creator_id"))
        {
            data->setCreatorId(resultSet->getInt64("creator_id"));
        }

        if (!resultSet->isNull("creator_name"))
        {
            data->setCreatorName(
                resultSet->getString("creator_name").asStdString()
            );
        }

        data->setUpdateTime(
            resultSet->getString("update_time").asStdString()
        );
        data->setCreateTime(
            resultSet->getString("create_time").asStdString()
        );
        return data;
    }
};

#endif // C4_COMMON_FILE_MAPPER_H
