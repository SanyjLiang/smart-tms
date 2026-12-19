#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:44:44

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
#ifndef _CAROUCEL_QUERY_
#define _CAROUCEL_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 司机分页查询对象
 */
class caroucelQuery : public oatpp::DTO
{
	DTO_INIT(caroucelQuery, DTO);
	// 轮播图类型（可选，未传时按 1 平台端处理）
	API_DTO_FIELD_REQUIRE(Int32, type, ZH_WORDS_GETTER("caroucel.field.type"), false);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CAROUCEL_QUERY_
