#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 16:45:00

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
#ifndef _AREA_CHILDREN_QUERY_
#define _AREA_CHILDREN_QUERY_

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query parameters for child area name list selection.
 */
class AreaChildrenQuery : public oatpp::DTO
{
	DTO_INIT(AreaChildrenQuery, DTO);

	static constexpr const char* ROOT_PARENT_CODE = "0";

	// 父级地区编码（传 0 查询顶级地区）
	DTO_FIELD(String, parentCode) = ROOT_PARENT_CODE;
	DTO_FIELD_INFO(parentCode) {
		info->description = ZH_WORDS_GETTER("area.field.parentCode");
		info->required = false;
	}

	// 可选地区名称模糊查询关键字
	DTO_FIELD(String, areaName) = "";
	DTO_FIELD_INFO(areaName) {
		info->description = ZH_WORDS_GETTER("area.field.areaNameQuery");
		info->required = false;
	}

public:
	// 校验父级地区编码是否存在
	std::string validate() const
	{
		if (!parentCode || parentCode->empty()) {
			return ZH_WORDS_GETTER("selection.error.area-parent-code");
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AREA_CHILDREN_QUERY_
