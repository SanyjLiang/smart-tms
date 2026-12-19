#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Celine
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
#include "domain/do/freedom/FileDownloadDO.h"

/**
 * 结果集 → 文件 DO 的映射器
 * 复用 freedom 的 FileDO：其 fileId 成员是 string 类型，
 * 故主键列用 getString 取（getInt64 的结果无法隐式转 string）
 */
class FileUrlMapper : public Mapper<PtrFileDO>
{
public:
	PtrFileDO mapper(ResultSet* resultSet) const override
	{
		auto file = std::make_shared<FileDO>();
		file->setFileId(resultSet->getString("file_id"));
		// file_name 允许为 NULL，取值前必须判空
		if (!resultSet->isNull("file_name")) {
			file->setFileName(resultSet->getString("file_name"));
		}
		file->setFileKey(resultSet->getString("file_key"));
		return file;
	}
};

#endif // !_FILEMAPPER_H_
