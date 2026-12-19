#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile,mooon
 @Date: 2026/11/24 15:40:00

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
#ifndef _FILE_MAPPER_H_
#define _FILE_MAPPER_H_

#include "Mapper.h"
#include "domain/do/file/FileDO.h"

// Row mapper: only the columns needed by the file URL query are mapped
class FileMapper : public Mapper<PtrFileDO>
{
public:
	PtrFileDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FileDO>();
		data->setFileId(resultSet->getUInt64("file_id"));
		data->setFileKey(resultSet->getString("file_key"));
		return data;
	}
};

class FileDownloadMapper : public Mapper<PtrFileDO>
{
public:
	PtrFileDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FileDO>();
		data->setFileKey(resultSet->getString("file_key"));
		if (!resultSet->isNull("file_name")) {
			data->setFileName(resultSet->getString("file_name"));
		}
		return data;
	}
};

#endif // !_FILE_MAPPER_H_
