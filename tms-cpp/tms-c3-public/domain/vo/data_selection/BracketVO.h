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
#ifndef _BRACKET_VO_
#define _BRACKET_VO_
#include "../../GlobalInclude.h"
#include "../../dto/data_selection/BracketDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// /data-selection/bracket/query-all 的响应
class BracketNamePageJsonVO : public JsonVO<BracketNamePageDTO::Wrapper>
{
	DTO_INIT(BracketNamePageJsonVO, JsonVO<BracketNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_VO_
