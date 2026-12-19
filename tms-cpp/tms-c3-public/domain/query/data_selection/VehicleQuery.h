#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/19 20:20:00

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
#ifndef _VEHICLE_QUERY_
#define _VEHICLE_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 车辆下拉的查询参数，分页字段来自 PageQuery
class VehicleQuery : public PageQuery
{
	DTO_INIT(VehicleQuery, PageQuery);
	// 按车牌号模糊匹配
	// 与 C8 组统一后改名：原 keyword，现 vehicleNumber
	DTO_FIELD(String, vehicleNumber) = "";
	DTO_FIELD_INFO(vehicleNumber) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("vehicle.field.keyword");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_VEHICLE_QUERY_
