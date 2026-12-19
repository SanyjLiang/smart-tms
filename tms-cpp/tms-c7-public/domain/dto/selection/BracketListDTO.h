#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _BRACKET_DTO_
#define _BRACKET_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class BracketDTO : public oatpp::DTO
{
	DTO_INIT(BracketDTO, DTO);
	API_DTO_FIELD_DEFAULT(UInt64, bracketId, ZH_WORDS_GETTER("bracket.field.bracketId"));
	API_DTO_FIELD_DEFAULT(String, bracketNo, ZH_WORDS_GETTER("bracket.field.bracketNo"));
	API_DTO_FIELD_DEFAULT(String, bracketType, ZH_WORDS_GETTER("bracket.field.type"));
};

class BracketPageDTO : public PageDTO<BracketDTO::Wrapper>
{
	DTO_INIT(BracketPageDTO, PageDTO<BracketDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_DTO_
