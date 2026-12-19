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
#include "WaybillLoadService.h"
#include "WaybillConstants.h"
#include "dao/waybill/WaybillDAO.h"

std::string WaybillLoadService::modify(const WaybillLoadInput& input)
{
	// Rule 1: the waybill must exist and must not be cancelled.
	auto state = WaybillDAO::queryState(input.waybillId);
	if (!state)
	{
		return "waybill not found";
	}
	if (state->waybillStatus == WaybillConst::kStatusCancelled)
	{
		return "waybill not found";
	}

	// Rule 2: one waybill can only have one voucher of each type,
	// so loading and unloading may each be recorded exactly once.
	const int exists = WaybillDAO::countVoucher(input.waybillId, input.type);
	if (exists > 0)
	{
		return "voucher of this type already exists";
	}

	// Rule 3: insert the voucher and update the waybill in one transaction,
	// so a failure never leaves a voucher without the matching waybill change.
	const bool saved = WaybillDAO::saveVoucherAndUpdateWaybill(
		input.waybillId,
		input.type,
		input.attachment,
		input.sceneAttachment,
		input.poundListAttachment,
		input.location,
		input.longitude,
		input.latitude,
		input.hasLocation,
		input.poundQuantity,
		input.hasPoundQuantity);

	if (!saved)
	{
		return "failed to save the voucher";
	}
	return "";
}
