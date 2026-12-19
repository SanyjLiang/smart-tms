#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:28:20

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
#ifndef _BRACKET_VO_
#define _BRACKET_VO_
#include "../../GlobalInclude.h"
#include "../../dto/wan/BracketDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 挂车详情显示JsonVO
 */
class BracketJsonVO : public JsonVO<BracketDTO::Wrapper> {
	DTO_INIT(BracketJsonVO, JsonVO<BracketDTO::Wrapper>);
};

/**
 * 挂车分页显示JsonVO
 */
class BracketPageJsonVO : public JsonVO<BracketPageDTO::Wrapper> {
	DTO_INIT(BracketPageJsonVO, JsonVO<BracketPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_VO_