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
#ifndef _WAYBILL_STATUS_VO_
#define _WAYBILL_STATUS_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/driver/waybill/WaybillStatusDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Json response of the "accept" and "complete" interfaces.
 * It is shared by the two controllers because both of them answer the
 * new status of one waybill and nothing else.
 */
class WaybillStatusJsonVO : public JsonVO<WaybillStatusDTO::Wrapper>
{
	DTO_INIT(WaybillStatusJsonVO, JsonVO<WaybillStatusDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_STATUS_VO_
