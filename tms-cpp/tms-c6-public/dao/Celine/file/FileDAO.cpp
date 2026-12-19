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
#include "stdafx.h"
#include "FileDAO.h"
#include "FileMapper.h"

PtrFileDO CelineFileDAO::selectById(const int64_t& fileId)
{
	// 显式列出所需列，禁止 select *
	string sql = "SELECT file_id, file_name, file_key FROM t_file WHERE file_id = ?";
	// executeQueryOne：查单条并映射为 DO
	// "%ll"：SQL 占位符参数格式，ll = int64，与入参 fileId 类型对应
	return sqlSession->executeQueryOne<PtrFileDO>(sql, FileUrlMapper(), "%ll", fileId);
}

PtrFileDO CelineFileDAO::selectByFileKey(const std::string& fileKey)
{
	// List the needed columns explicitly, never select *
	string sql = "SELECT file_id, file_name, file_key FROM t_file WHERE file_key = ?";
	// "%s": the parameter is bound as a string
	return sqlSession->executeQueryOne<PtrFileDO>(sql, FileUrlMapper(), "%s", fileKey);
}
