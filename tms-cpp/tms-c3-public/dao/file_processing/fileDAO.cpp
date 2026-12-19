#include "stdafx.h"
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mofei
 @Date: 2026/12/11 21:05:00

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
#include "fileDAO.h"
#include "fileMapper.h"

namespace
{
	// The column list must be kept in sync with PtrFileMapper.
	const char* FILE_COLUMNS =
		"file_id,file_name,file_size,file_key,file_type,"
		"creator_id,creator_name,create_time,update_time";
}

PtrFileDO FileDAO::selectByFileKey(const std::string& fileKey)
{
	std::string sql = "SELECT ";
	sql += FILE_COLUMNS;
	sql += " FROM t_file WHERE file_key = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, fileKey);
	return sqlSession->executeQueryOne<PtrFileDO>(sql, PtrFileMapper(), params);
}
