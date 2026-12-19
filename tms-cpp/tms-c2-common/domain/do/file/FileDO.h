#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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

#include "../DoInclude.h"

/**
 * File data object, maps to table t_file.
 */
class FileDO : public BaseDO
{
	// File ID
	MYSQL_SYNTHESIZE(uint64_t, fileId, FileId);
	// Folder type
	MYSQL_SYNTHESIZE(int, folderType, FolderType);
	// File name
	MYSQL_SYNTHESIZE(string, fileName, FileName);
	// File size
	MYSQL_SYNTHESIZE(string, fileSize, FileSize);
	// File key used to locate the file
	MYSQL_SYNTHESIZE(string, fileKey, FileKey);
	// File type
	MYSQL_SYNTHESIZE(string, fileType, FileType);
	// Creator ID
	MYSQL_SYNTHESIZE(uint64_t, creatorId, CreatorId);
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
		MYSQL_ADD_FIELD("file_name", "s", fileName);
		MYSQL_ADD_FIELD("file_size", "s", fileSize);
		MYSQL_ADD_FIELD("file_key", "s", fileKey);
		MYSQL_ADD_FIELD_NULLABLE("file_type", "s", fileType, true);
		MYSQL_ADD_FIELD("creator_id", "ull", creatorId);
		MYSQL_ADD_FIELD("creator_name", "s", creatorName);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<FileDO> PtrFileDO;

#endif // !_FILE_DO_H_
