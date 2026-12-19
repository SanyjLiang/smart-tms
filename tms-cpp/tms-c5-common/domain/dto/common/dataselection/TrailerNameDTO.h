#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanglong
 @Date: 2026/11/21 00:40:00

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
#ifndef _TRAILER_NAME_DTO_
#define _TRAILER_NAME_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Trailer name data transfer object, only id and name are exposed
 * to the drop-down component.
 */
class TrailerNameDTO : public oatpp::DTO
{
	DTO_INIT(TrailerNameDTO, DTO);
	// Primary key, mapped from t_bracket.bracket_id by the dao layer
	DTO_FIELD(Int64, bracketId);
	DTO_FIELD_INFO(bracketId) {
		info->description = ZH_WORDS_GETTER("common.field.id");
		info->required = true;
	}
	// Trailer number, mapped from t_bracket.bracket_no by the dao layer
	DTO_FIELD(String, bracketNo);
	DTO_FIELD_INFO(bracketNo) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = true;
	}
	// Trailer type, mapped from t_bracket.type by the dao layer
	DTO_FIELD(String, bracketType);
	DTO_FIELD_INFO(bracketType) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = false;
	}
public:
	// Sample values, they are shown by the Swagger response example
	TrailerNameDTO() {
		this->bracketId = Int64(2001);
		this->bracketNo = ZH_WORDS_GETTER("common.sample.trailer-1");
	}
};

/**
 * Page data of the trailer name list.
 */
class TrailerNamePageDTO : public PageDTO<TrailerNameDTO::Wrapper>
{
	DTO_INIT(TrailerNamePageDTO, PageDTO<TrailerNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_TRAILER_NAME_DTO_
