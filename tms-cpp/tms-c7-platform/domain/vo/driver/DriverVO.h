#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/24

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

#ifndef _DRIVER_VO_
#define _DRIVER_VO_

#include "../../GlobalInclude.h"
#include "../../dto/driver/DriverDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver page list response object.
 */
class DriverPageVO : public JsonVO<DriverPageDTO::Wrapper>
{
	DTO_INIT(DriverPageVO, JsonVO<DriverPageDTO::Wrapper>);
};

/**
 * Driver detail response object.
 */
class DriverDetailVO : public JsonVO<DriverDetailDTO::Wrapper>
{
	DTO_INIT(DriverDetailVO, JsonVO<DriverDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_VO_
