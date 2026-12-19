#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: t
 @Date: 2026/11/25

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
 * Area data transfer object, it is one item of the child area list.
 *
 * adcode is the area code stored in t_area.area_code, it is also the
 * value kept in the address fields of the order and voucher tables,
 * that is why the string type is used here instead of a number: the
 * value is a plain code, not a number which needs arithmetic.
 */
class AreaDTO : public oatpp::DTO
{
	DTO_INIT(AreaDTO, DTO);
	// Area code, mapped from t_area.area_code by the dao layer
	DTO_FIELD(String, areaCode);
	DTO_FIELD_INFO(areaCode) {
		info->description = ZH_WORDS_GETTER("common.field.adcode");
		info->required = true;
	}
	// Area name, mapped from t_area.area_name by the dao layer
	DTO_FIELD(String, areaName);
	DTO_FIELD_INFO(areaName) {
		info->description = ZH_WORDS_GETTER("common.field.area-name");
		info->required = true;
	}
	// Area level, 1 province, 2 city, 3 district
	DTO_FIELD(Int32, level);
	DTO_FIELD_INFO(level) {
		info->description = ZH_WORDS_GETTER("common.field.area-level");
		info->required = true;
	}
	// Parent area code, 0 means the area has no parent
	DTO_FIELD(String, parentCode);
	DTO_FIELD_INFO(parentCode) {
		info->description = ZH_WORDS_GETTER("common.field.parent-code");
		info->required = true;
	}
	// Number of the child areas, 0 means the area is a leaf
	DTO_FIELD(Int32, subCount);
	DTO_FIELD_INFO(subCount) {
		info->description = ZH_WORDS_GETTER("common.field.area-level");
		info->required = false;
	}
public:
	// Sample values, they are shown by the Swagger response example
	AreaDTO() {
		this->areaCode = "410000";
		this->areaName = ZH_WORDS_GETTER("common.sample.area-province");
		this->level = 1;
		this->parentCode = "0";
		this->subCount = 16;
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_AREA_DTO_
