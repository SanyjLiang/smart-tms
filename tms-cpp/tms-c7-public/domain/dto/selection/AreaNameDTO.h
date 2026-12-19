#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 22:50:00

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
#ifndef _AREA_NAME_DTO_
#define _AREA_NAME_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Region item returned by child area name selection.
 */
class AreaNameDTO : public oatpp::DTO
{
	DTO_INIT(AreaNameDTO, DTO);

	// 地区编码
	DTO_FIELD(String, areaCode);
	DTO_FIELD_INFO(areaCode) {
		info->description = ZH_WORDS_GETTER("area.field.areaCode");
	}

	// 地区名称
	DTO_FIELD(String, areaName);
	DTO_FIELD_INFO(areaName) {
		info->description = ZH_WORDS_GETTER("area.field.areaName");
	}

	// 直属子级地区数量
	DTO_FIELD(Int32, subCount) = 0;
	DTO_FIELD_INFO(subCount) {
		info->description = ZH_WORDS_GETTER("area.field.childCount");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AREA_NAME_DTO_
