#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Fengyue
 @Date: 2026/11/25 16:38:39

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
#ifndef _FILE_DO_H_
#define _FILE_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * File data object, mapped to table t_file.
 */
class FileDO : public BaseDO
{
	// Primary key, File id
	MYSQL_SYNTHESIZE(uint64_t, fileId, FileId);
	// Folder type
	MYSQL_SYNTHESIZE(int, folderType, FolderType);
	// File name
	MYSQL_SYNTHESIZE(string, fileName, FileName);
	// File size
	MYSQL_SYNTHESIZE(int, fileSize, FileSize);
	// File key
	MYSQL_SYNTHESIZE(string, fileKey, FileKey);
	// File type
	MYSQL_SYNTHESIZE(string, fileType, FileType);
	// Creator id
	MYSQL_SYNTHESIZE(int64_t, creatorId, CreatorId);
	// Creator name
	MYSQL_SYNTHESIZE(string, creatorName, CreatorName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	FileDO() : BaseDO("t_file")
	{
		MYSQL_ADD_FIELD_PK("file_id", "ull", fileId);
		MYSQL_ADD_FIELD("folder_type", "i", folderType);
		MYSQL_ADD_FIELD_NULLABLE("file_name", "s", fileName, true);
		MYSQL_ADD_FIELD_NULLABLE("file_size", "i", fileSize, true);
		MYSQL_ADD_FIELD("file_key", "s", fileKey);
		MYSQL_ADD_FIELD("file_type", "s", fileType);
		MYSQL_ADD_FIELD_NULLABLE("creator_id", "ll", creatorId, true);
		MYSQL_ADD_FIELD_NULLABLE("creator_name", "s", creatorName, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<FileDO> PtrFileDO;

#endif // !_FILE_DO_H_
