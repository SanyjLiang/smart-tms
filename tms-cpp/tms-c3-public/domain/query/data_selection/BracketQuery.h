/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/20 15:20:00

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
#ifndef _BRACKET_QUERY_
#define _BRACKET_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 挂车下拉的查询参数，分页字段来自 PageQuery
class BracketQuery : public PageQuery
{
	DTO_INIT(BracketQuery, PageQuery);
	// 按挂车号模糊匹配
	// 与 C8 组统一：原 keyword，现 bracketNo
	DTO_FIELD(String, bracketNo) = "";
	DTO_FIELD_INFO(bracketNo) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("bracket.field.keyword");
	}

	// 与 C8 组统一：可指定车辆，返回该车可用的挂车（0 表示不按车辆过滤）
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("bracket.field.vehicleId");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_QUERY_
