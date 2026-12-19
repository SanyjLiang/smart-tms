#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/29 21:50:00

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
#ifndef _BRACKET_DAO_
#define _BRACKET_DAO_
#include "BaseDAO.h"
#include "domain/do/wan/BracketDO.h"
#include <cstdint>
#include <string>

/**
 * 托架表数据访问对象
 * 说明：按框架约定只扩展查询逻辑，新增/修改直接复用 BaseDAO 的 insert、update
 */
class BracketDAO : public BaseDAO
{
public:
	// 按主键查询详情（自动过滤已软删数据）
	PtrBracketDO selectById(int64_t bracketId, int64_t enterpriseId);
	// 判断同一企业下托架号是否已存在，excludeBracketId 用于修改时排除自身
	bool existsBracketNo(int64_t enterpriseId, const std::string& bracketNo, int64_t excludeBracketId = 0);
};
#endif // !_BRACKET_DAO_
