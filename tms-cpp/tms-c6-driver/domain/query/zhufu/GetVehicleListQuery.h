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
#ifndef _GET_VEHICLE_LIST_QUERY_
#define _GET_VEHICLE_LIST_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 车辆列表查询条件对象
 */
class GetVehicleListQuery : public PageQuery
{
	DTO_INIT(GetVehicleListQuery, PageQuery);
	// * keyword: match vehicle number, owner or driver name
	DTO_FIELD(String, keyword);
	DTO_FIELD_INFO(keyword) {
		info->description = ZH_WORDS_GETTER("vehicle.field.keyword");
	}
	// plate number filter
	DTO_FIELD(String, vehicle_number);
	DTO_FIELD_INFO(vehicle_number) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_number");
	}
	// * business mode multi-select, comma separated: 1 internal, 2 attached, 3 dispatched
	DTO_FIELD(String, business_mode);
	DTO_FIELD_INFO(business_mode) {
		info->description = ZH_WORDS_GETTER("vehicle.field.business_mode");
	}
	// * audit status multi-select, comma separated: 1 pending, 2 passed, 3 rejected
	DTO_FIELD(String, audit_status);
	DTO_FIELD_INFO(audit_status) {
		info->description = ZH_WORDS_GETTER("vehicle.field.audit_status");
	}
	// create date, format yyyy-MM-dd
	DTO_FIELD(String, create_date);
	DTO_FIELD_INFO(create_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.create_date");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_VEHICLE_LIST_QUERY_
