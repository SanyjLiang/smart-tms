#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/21 10:00:00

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
#ifndef _GET_VEHICLE_DETAIL_VO_
#define _GET_VEHICLE_DETAIL_VO_

#include "../../GlobalInclude.h"
#include "../../dto/zhufu/GetVehicleDetailDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * ³µÁ¾ÏêÇé·µ»ØJson
 */
class GetVehicleDetailJsonVO : public JsonVO<GetVehicleDetailDTO::Wrapper>
{
	DTO_INIT(GetVehicleDetailJsonVO, JsonVO<GetVehicleDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_VEHICLE_DETAIL_VO_
