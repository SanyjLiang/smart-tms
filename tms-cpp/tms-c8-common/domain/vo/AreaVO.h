#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 12:30:00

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
#ifndef _AREA_VO_H_
#define _AREA_VO_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One area item of the area selector: code, name and child count.
 */
class AreaVO : public oatpp::DTO
{
	DTO_INIT(AreaVO, DTO);

	// Area code
	API_DTO_FIELD_REQUIRE(String, areaCode, ZH_WORDS_GETTER("data-selection.field.areaCode"), true);
	// Area name
	API_DTO_FIELD_REQUIRE(String, areaName, ZH_WORDS_GETTER("data-selection.field.areaName"), true);
	// Number of child areas
	API_DTO_FIELD_REQUIRE(Int32, subCount, ZH_WORDS_GETTER("data-selection.field.subCount"), true);

public:
	AreaVO()
	{
		areaCode = "110000";
		areaName = "Beijing";
		subCount = 16;
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AREA_VO_H_
