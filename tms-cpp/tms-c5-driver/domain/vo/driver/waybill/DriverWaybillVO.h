#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: pipi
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
#ifndef _DRIVER_WAYBILL_VO_
#define _DRIVER_WAYBILL_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/driver/waybill/DriverWaybillDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Json response of the paged driver waybill list.
 */
class DriverWaybillPageJsonVO : public JsonVO<DriverWaybillPageDTO::Wrapper>
{
	DTO_INIT(DriverWaybillPageJsonVO, JsonVO<DriverWaybillPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_WAYBILL_VO_
