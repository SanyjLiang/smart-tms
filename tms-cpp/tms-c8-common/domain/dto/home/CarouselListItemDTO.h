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
#ifndef _CAROUSEL_LIST_ITEM_DTO_H_
#define _CAROUSEL_LIST_ITEM_DTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One carousel item of the mobile home page.
 */
class CarouselListItemDTO : public oatpp::DTO
{
	DTO_INIT(CarouselListItemDTO, DTO);

	// Picture ID
	API_DTO_FIELD_REQUIRE(UInt64, picId, ZH_WORDS_GETTER("home.field.picId"), true);
	// Picture title
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("home.field.title"), true);
	// Picture URL
	API_DTO_FIELD_REQUIRE(String, imageUrl, ZH_WORDS_GETTER("home.field.imageUrl"), true);
	// Display order
	API_DTO_FIELD_REQUIRE(Int32, sequence, ZH_WORDS_GETTER("home.field.sequence"), true);
};

/**
 * Carousel list payload of the home page response.
 */
class CarouselListDTO : public oatpp::DTO
{
	DTO_INIT(CarouselListDTO, DTO);

	// Carousel items
	DTO_FIELD(oatpp::List<CarouselListItemDTO::Wrapper>, rows) =
		oatpp::List<CarouselListItemDTO::Wrapper>::createShared();
	DTO_FIELD_INFO(rows)
	{
		info->description = ZH_WORDS_GETTER("home.field.carouselList");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAROUSEL_LIST_ITEM_DTO_H_
