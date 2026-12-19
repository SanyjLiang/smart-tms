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
#ifndef _FILEMAPPER_H_
#define _FILEMAPPER_H_
#include "Mapper.h"
#include "../../domain/do/file/FileDO.h"

// 查询结果一行  FileDO。列顺序要和 FileDAO 里 SELECT 的列保持一致
class FileMapper : public Mapper<FileDO> {
public:
    FileDO mapper(ResultSet* resultSet) const override {
        FileDO data;
        data.setFileId(resultSet->getInt64(1));
        data.setFolderType(resultSet->getInt(2));
        data.setFileName(resultSet->getString(3));
        data.setFileSize(resultSet->getInt(4));
        data.setFileKey(resultSet->getString(5));
        data.setFileType(resultSet->getString(6));
        data.setCreatorId(resultSet->getInt64(7));
        data.setCreatorName(resultSet->getString(8));
        data.setUpdateTime(resultSet->getString(9));
        data.setCreateTime(resultSet->getString(10));
        return data;
    }
};

#endif // !_FILEMAPPER_H_
