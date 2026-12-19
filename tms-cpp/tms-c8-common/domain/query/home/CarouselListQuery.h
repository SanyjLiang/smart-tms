#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 14:25:00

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
#ifndef _CAROUSEL_LIST_QUERY_H_
#define _CAROUSEL_LIST_QUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Carousel list query of the mobile home page.
 */
class CarouselListQuery : public oatpp::DTO
{
	DTO_INIT(CarouselListQuery, DTO);

	// Carousel type, 1 by default
	API_DTO_FIELD(Int32, type, ZH_WORDS_GETTER("home.field.carouselType"), false, 1);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAROUSEL_LIST_QUERY_H_
