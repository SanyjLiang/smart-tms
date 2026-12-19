/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/20 15:20:00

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

#include OATPP_CODEGEN_BEGIN(DTO)

// 挂车下拉的一项：挂车号是显示文本，型号是右侧灰字
class BracketNameDTO : public oatpp::DTO
{
	DTO_INIT(BracketNameDTO, DTO);
	// t_bracket.bracket_id，选项值
	DTO_FIELD(UInt64, bracketId);
	DTO_FIELD_INFO(bracketId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("bracket.field.bracketId");
	}
	// t_bracket.bracket_no，下拉里显示的挂车号
	DTO_FIELD(String, bracketNo) = ZH_WORDS_GETTER("bracket.example.bracketNo");
	DTO_FIELD_INFO(bracketNo) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("bracket.field.bracketNo");
	}
	// t_bracket.type，右侧的型号说明
	// 与 C8 组统一：原 type，现 bracketType
	DTO_FIELD(String, bracketType) = ZH_WORDS_GETTER("bracket.example.type");
	DTO_FIELD_INFO(bracketType) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("bracket.field.type");
	}
};

// 下拉选项的分页结果
class BracketNamePageDTO : public PageDTO<BracketNameDTO::Wrapper>
{
	DTO_INIT(BracketNamePageDTO, PageDTO<BracketNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_DTO_
