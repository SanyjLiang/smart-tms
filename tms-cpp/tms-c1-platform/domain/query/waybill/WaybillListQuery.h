#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c1-platform waybill group
 @Date: 2026/11/21 20:05:00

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

#ifndef _WAYBILLLISTQUERY_H_
#define _WAYBILLLISTQUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query conditions of the waybill list (conditions plus pagination).
 * The pagination parameters pageIndex and pageSize are inherited from
 * PageQuery and default to 1 and 10.
 * The field set is aligned with the c8 branch so that both platforms
 * expose exactly the same request contract.
 */
class WaybillListQuery : public PageQuery
{
	DTO_INIT(WaybillListQuery, PageQuery);

	// Keyword, fuzzy match on the waybill number
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("waybill.field.keywords"));
	// Waybill number, fuzzy match
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
	// Order id
	API_DTO_FIELD_DEFAULT(Int64, orderId, ZH_WORDS_GETTER("waybill.field.orderId"));
	// Shipper id
	API_DTO_FIELD_DEFAULT(Int64, shipperId, ZH_WORDS_GETTER("waybill.field.shipperId"));
	// Driver id
	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("waybill.field.driverId"));
	// Vehicle id
	API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("waybill.field.vehicleId"));
	// Fleet id
	API_DTO_FIELD_DEFAULT(Int64, fleetId, ZH_WORDS_GETTER("waybill.field.fleetId"));
	// Waybill status (10 waiting, 20 transporting, 30 finished, 50 cancelled)
	API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
	// Audit status
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("waybill.field.auditStatus"));
	// Pay status
	API_DTO_FIELD_DEFAULT(Int32, payStatus, ZH_WORDS_GETTER("waybill.field.payStatus"));
	// Settle type
	API_DTO_FIELD_DEFAULT(Int32, settleType, ZH_WORDS_GETTER("waybill.field.settleType"));
	// Settle mode
	API_DTO_FIELD_DEFAULT(Int32, settleMode, ZH_WORDS_GETTER("waybill.field.settleMode"));
	// Lower bound of the create time, format yyyy-MM-dd
	API_DTO_FIELD_DEFAULT(String, startTime, ZH_WORDS_GETTER("waybill.field.startTime"));
	// Upper bound of the create time, format yyyy-MM-dd, the whole day is included
	API_DTO_FIELD_DEFAULT(String, endTime, ZH_WORDS_GETTER("waybill.field.endTime"));

public:
	// Data validation: returns an empty string when the query is valid
	std::string validate()
	{
		if (pageIndex && pageIndex.getValue(1) < 1)
			return "pageIndex invalidate.";
		if (pageSize)
		{
			const uint64_t size = pageSize.getValue(10);
			if (size < 1 || size > 100)
				return "pageSize invalidate.";
		}
		if (waybillNumber && waybillNumber->length() > 100)
			return "waybillNumber is too long.";
		if (keywords && keywords->length() > 100)
			return "keywords is too long.";
		if (waybillStatus && waybillStatus.getValue(0) != 0)
		{
			// 10 waiting / 20 transporting / 30 finished / 50 cancelled
			const int32_t status = waybillStatus.getValue(0);
			if (status != 10 && status != 20 && status != 30 && status != 50)
				return "waybillStatus invalidate.";
		}
		if (auditStatus && auditStatus.getValue(0) < 0)
			return "auditStatus invalidate.";
		if (payStatus && payStatus.getValue(0) < 0)
			return "payStatus invalidate.";
		if (settleType && settleType.getValue(0) < 0)
			return "settleType invalidate.";
		if (settleMode && settleMode.getValue(0) < 0)
			return "settleMode invalidate.";
		if (orderId && orderId.getValue(0) <= 0)
			return "orderId invalidate.";
		if (shipperId && shipperId.getValue(0) <= 0)
			return "shipperId invalidate.";
		if (driverId && driverId.getValue(0) <= 0)
			return "driverId invalidate.";
		if (vehicleId && vehicleId.getValue(0) <= 0)
			return "vehicleId invalidate.";
		if (fleetId && fleetId.getValue(0) <= 0)
			return "fleetId invalidate.";
		if (startTime && startTime->length() > 32)
			return "startTime is too long.";
		if (endTime && endTime->length() > 32)
			return "endTime is too long.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILLLISTQUERY_H_
