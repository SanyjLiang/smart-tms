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
#ifndef _SHIPPER_NAME_VO_
#define _SHIPPER_NAME_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/ShipperNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Json response of a single shipper name.
 */
class ShipperNameJsonVO : public JsonVO<ShipperNameDTO::Wrapper>
{
	DTO_INIT(ShipperNameJsonVO, JsonVO<ShipperNameDTO::Wrapper>);
};

/**
 * Json response of the paged shipper name list.
 */
class ShipperNamePageJsonVO : public JsonVO<ShipperNamePageDTO::Wrapper>
{
	DTO_INIT(ShipperNamePageJsonVO, JsonVO<ShipperNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SHIPPER_NAME_VO_
