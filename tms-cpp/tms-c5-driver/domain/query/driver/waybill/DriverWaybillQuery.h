#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
 @Date: 2026/11/28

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
#ifndef _DRIVER_WAYBILL_QUERY_
#define _DRIVER_WAYBILL_QUERY_

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the driver waybill list (keyword + status + paging).
 * The pageIndex and pageSize fields are inherited from PageQuery.
 *
 * The driver id is not part of the request, it is taken from the login
 * identity by the controller, so one driver can never read the waybills
 * of another driver.
 *
 * The expenseStatus condition follows the status tabs of the mobile
 * page: not applied and paid are two sub states of the finished waybill, they come from
 * the payable settlement of the waybill, not from waybill_status.
 */
class DriverWaybillQuery : public PageQuery
{
	DTO_INIT(DriverWaybillQuery, PageQuery);
	// Search keyword, it matches the waybill number, order number, container number and lead seal number
	DTO_FIELD(String, keyword);
	DTO_FIELD_INFO(keyword) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.keyword");
		info->required = false;
	}
	// Waybill status, 10 waiting for a driver, 20 in transit, 30 finished, 50 voided
	DTO_FIELD(Int32, waybillStatus);
	DTO_FIELD_INFO(waybillStatus) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillStatus");
		info->required = false;
	}
	// Payable settlement status, 1 not applied, 2 paid
	DTO_FIELD(Int32, expenseStatus);
	DTO_FIELD_INFO(expenseStatus) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.expenseStatus");
		info->required = false;
	}
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		if (!pageIndex || pageIndex.getValue(0) == 0)
			return "pageIndex must be greater than 0.";
		if (!pageSize || pageSize.getValue(0) == 0 || pageSize.getValue(0) > 100)
			return "pageSize must be between 1 and 100.";
		if (keyword && keyword->size() > 100)
			return "keyword must not exceed 100 characters.";
		if (waybillStatus)
		{
			const int32_t value = waybillStatus.getValue(0);
			if (value != 10 && value != 20 && value != 30 && value != 50)
				return "waybillStatus must be 10, 20, 30 or 50.";
		}
		if (expenseStatus)
		{
			const int32_t value = expenseStatus.getValue(0);
			if (value != 1 && value != 2)
				return "expenseStatus must be 1 or 2.";
		}
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_WAYBILL_QUERY_
