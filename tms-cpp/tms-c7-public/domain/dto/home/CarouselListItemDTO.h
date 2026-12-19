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
#ifndef HOME_CAROUSEL_LIST_ITEM_DTO_H
#define HOME_CAROUSEL_LIST_ITEM_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Single carousel banner item returned for mobile home page.
 */
class CarouselListItemDTO : public oatpp::DTO
{
	DTO_INIT(CarouselListItemDTO, DTO);

	// 图片编号（t_pic.pic_id）
	DTO_FIELD(UInt64, picId);
	DTO_FIELD_INFO(picId) {
		info->description = ZH_WORDS_GETTER("home.field.pic-id");
	}

	// Picture title (t_pic.title)
	DTO_FIELD(String, title);
	DTO_FIELD_INFO(title) {
		info->description = ZH_WORDS_GETTER("home.field.title");
	}

	// Picture access URL resolved from t_pic.img_key
	DTO_FIELD(String, imageUrl);
	DTO_FIELD_INFO(imageUrl) {
		info->description = ZH_WORDS_GETTER("home.field.image-url");
	}

	// Display sort sequence (t_pic.seq)
	DTO_FIELD(Int32, sequence);
	DTO_FIELD_INFO(sequence) {
		info->description = ZH_WORDS_GETTER("home.field.sequence");
	}
};

/**
 * Wrapper DTO containing ordered carousel banner items.
 */
class CarouselListDTO : public oatpp::DTO
{
	DTO_INIT(CarouselListDTO, DTO);

	// Ordered carousel banner list
	DTO_FIELD(List<CarouselListItemDTO::Wrapper>, rows) = {};
	DTO_FIELD_INFO(rows) {
		info->description = ZH_WORDS_GETTER("home.field.carousel-list");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // HOME_CAROUSEL_LIST_ITEM_DTO_H
