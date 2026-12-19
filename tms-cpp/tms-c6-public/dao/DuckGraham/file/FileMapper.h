#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2025/07/16 15:47:39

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
#include "../../../domain/do/freedom/FileDownloadDO.h"

class FileMapper : public Mapper<PtrFileDO>
{
public:
	PtrFileDO mapper(ResultSet* resultSet) const override
	{
		PtrFileDO file = std::make_shared<FileDO>();

		// bigint -> long long，用 getInt64
		file->setFileId(resultSet->getString("file_id"));
		file->setFolderType(resultSet->getInt("folder_type"));
		file->setFileName(resultSet->getString("file_name"));
		file->setFileSize(resultSet->getInt("file_size"));
		file->setFileKey(resultSet->getString("file_key"));
		file->setFileType(resultSet->getString("file_type"));
		// bigint -> long long
		file->setCreatorId(resultSet->getString("creator_id"));
		file->setCreatorName(resultSet->getString("creator_name"));
		file->setUpdateTime(resultSet->getString("update_time"));
		file->setCreateTime(resultSet->getString("create_time"));

		return file;
	}
};

#endif // !_FILEMAPPER_H_





