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
#ifndef _FILEDAO_H_
#define _FILEDAO_H_

#include "BaseDAO.h"
// t_file 的 DO 由 freedom 书写（FileDownloadDO.h），全组共用，直接引用
#include "domain/do/freedom/FileDownloadDO.h"

/**
 * 文件数据操作类（t_file）
 * 命名规约（README）：查询单个用 query/get/select 前缀 → selectById
 */
class CelineFileDAO : public BaseDAO
{
public:
	// 根据文件ID查询文件信息（file_id 为 bigint）
	PtrFileDO selectById(const int64_t& fileId);

	// Query file metadata by its storage key, nullptr when the key is not registered
	PtrFileDO selectByFileKey(const std::string& fileKey);
};

#endif // !_FILEDAO_H_
