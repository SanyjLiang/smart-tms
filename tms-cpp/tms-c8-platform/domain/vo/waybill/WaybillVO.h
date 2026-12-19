#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouyiyekaixin
 @Date: 2026/11/19 10:00:00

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
#ifndef _WAYBILL_VO_
#define _WAYBILL_VO_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/WaybillPageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * JSON response containing a paged waybill list.
 */
class WaybillPageJsonVO : public JsonVO<WaybillPageDTO::Wrapper>
{
    DTO_INIT(WaybillPageJsonVO, JsonVO<WaybillPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_VO_
