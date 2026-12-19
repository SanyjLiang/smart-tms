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
#ifndef _TRAILER_NAME_VO_
#define _TRAILER_NAME_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/TrailerNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Json response of a single trailer name.
 */
class TrailerNameJsonVO : public JsonVO<TrailerNameDTO::Wrapper>
{
	DTO_INIT(TrailerNameJsonVO, JsonVO<TrailerNameDTO::Wrapper>);
};

/**
 * Json response of the paged trailer name list.
 */
class TrailerNamePageJsonVO : public JsonVO<TrailerNamePageDTO::Wrapper>
{
	DTO_INIT(TrailerNamePageJsonVO, JsonVO<TrailerNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_TRAILER_NAME_VO_
