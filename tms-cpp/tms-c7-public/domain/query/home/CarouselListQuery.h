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
#ifndef HOME_CAROUSEL_LIST_QUERY_H
#define HOME_CAROUSEL_LIST_QUERY_H

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query parameters for home carousel list.
 */
class CarouselListQuery : public oatpp::DTO
{
	DTO_INIT(CarouselListQuery, DTO);

	static constexpr v_int32 PLATFORM_TYPE = 1;
	static constexpr v_int32 DRIVER_TYPE = 2;

	// Carousel target client type (1: platform, 2: driver)
	DTO_FIELD(Int32, type) = PLATFORM_TYPE;
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("home.field.carousel-type");
		info->required = false;
	}

public:
	// Validate carousel client type against allowed values
	std::string validate() const
	{
		if (!type) {
			return ZH_WORDS_GETTER("home.error.carousel-type");
		}
		const v_int32 val = type.getValue(0);
		if (val != PLATFORM_TYPE && val != DRIVER_TYPE) {
			return ZH_WORDS_GETTER("home.error.carousel-type");
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // HOME_CAROUSEL_LIST_QUERY_H
