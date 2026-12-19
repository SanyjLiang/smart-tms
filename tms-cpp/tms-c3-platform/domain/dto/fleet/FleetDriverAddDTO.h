#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:17:41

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
#ifndef _DRIVER_DTO_
#define _DRIVER_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 司机新增数据传输对象
 */
class FleetDriverAddDTO : public oatpp::DTO
{
	DTO_INIT(FleetDriverAddDTO, DTO);

	// 车队编号
	//API_DTO_FIELD_DEFAULT(Int64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"));	// controller.h 中已主动接收，不需要了
	// 司机编号列表
	API_DTO_FIELD_DEFAULT(List<UInt64>, driverIds, ZH_WORDS_GETTER("fleet.field.driverIds"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_DTO_