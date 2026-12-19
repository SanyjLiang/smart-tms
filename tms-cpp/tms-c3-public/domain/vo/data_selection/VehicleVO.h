#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/19 20:40:00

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
#ifndef _VEHICLE_VO_
#define _VEHICLE_VO_
#include "../../GlobalInclude.h"
#include "../../dto/data_selection/VehicleDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// /data-selection/vehicle/query-all 的响应
class VehicleNamePageJsonVO : public JsonVO<VehicleNamePageDTO::Wrapper>
{
	DTO_INIT(VehicleNamePageJsonVO, JsonVO<VehicleNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_VEHICLE_VO_
