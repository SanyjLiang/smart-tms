/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/12/01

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
#include "stdafx.h"
#include "WaybillLeadSealService.h"
#include "WaybillConstants.h"
#include "SimpleDateTimeFormat.h"
#include "dao/waybill/WaybillDAO.h"

std::string WaybillLeadSealService::modify(std::int64_t waybillId,
	const std::string& leadSealNumber,
	const std::string& previousLeadSealNumber, std::string& updateTime)
{
	// Rule 1: the waybill must exist and must not be cancelled.
	auto state = WaybillDAO::queryState(waybillId);
	if (!state)
	{
		return "waybill not found";
	}
	if (state->waybillStatus == WaybillConst::kStatusCancelled)
	{
		return "waybill not found";
	}

	// Rule 2: once the receivable settlement has been submitted,
	// the waybill is frozen and must not be modified.
	if (state->submitReceiveFlag != 0)
	{
		return "waybill has submitted receivable settlement, lead seal number cannot be modified";
	}

	// Rule 3: only container transport orders carry a lead seal number.
	auto businessType = WaybillDAO::queryOrderBusinessType(state->orderId);
	if (!businessType)
	{
		return "order of the waybill not found";
	}
	if (*businessType != WaybillConst::kBusinessTypeContainerTransport)
	{
		return "only container transport orders support lead seal number";
	}

	// All rules passed, persist the change.
	// MySQL reports 0 affected rows when the value does not change,
	// so the row count must not be used to detect a missing waybill here.
	updateTime = SimpleDateTimeFormat::format();
    if (!WaybillDAO::updateLeadSeal(waybillId, leadSealNumber, previousLeadSealNumber, updateTime))
        return "Lead seal has changed";
	return "";
}
