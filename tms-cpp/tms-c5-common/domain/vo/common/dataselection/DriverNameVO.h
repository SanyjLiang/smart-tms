#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: t
 @Date: 2026/11/25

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
#ifndef _DRIVER_NAME_VO_
#define _DRIVER_NAME_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/DriverNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Json response of a single driver name.
 */
class DriverNameJsonVO : public JsonVO<DriverNameDTO::Wrapper>
{
	DTO_INIT(DriverNameJsonVO, JsonVO<DriverNameDTO::Wrapper>);
};

/**
 * Json response of the paged driver name list.
 */
class DriverNamePageJsonVO : public JsonVO<DriverNamePageDTO::Wrapper>
{
	DTO_INIT(DriverNamePageJsonVO, JsonVO<DriverNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_NAME_VO_
