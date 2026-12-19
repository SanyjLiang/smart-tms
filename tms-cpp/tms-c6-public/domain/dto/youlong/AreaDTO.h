#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/22 16:30:00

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
#ifndef _AREA_DTO_
#define _AREA_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * AreaDTO - maps to t_area table.
 * Field names keep identical to the table columns.
 */
class AreaDTO : public oatpp::DTO
{
	DTO_INIT(AreaDTO, DTO);
	DTO_FIELD(UInt32, areaCode);
	DTO_FIELD_INFO(areaCode) {
		info->description = ZH_WORDS_GETTER("data-selection.field.areaCode");
	}
	DTO_FIELD(UInt32, parentCode);
	DTO_FIELD_INFO(parentCode) {
		info->description = ZH_WORDS_GETTER("data-selection.field.parentCode");
	}
	DTO_FIELD(String, areaName);
	DTO_FIELD_INFO(areaName) {
		info->description = ZH_WORDS_GETTER("data-selection.field.areaName");
	}
	DTO_FIELD(String, fullName);
	DTO_FIELD_INFO(fullName) {
		info->description = ZH_WORDS_GETTER("area.field.fullName");
	}
	DTO_FIELD(Int32, depth);
	DTO_FIELD_INFO(depth) {
		info->description = ZH_WORDS_GETTER("area.field.depth");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_AREA_DTO_