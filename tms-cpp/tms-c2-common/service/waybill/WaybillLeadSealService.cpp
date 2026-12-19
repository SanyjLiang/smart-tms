/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/26 17:00:00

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

#include "SimpleDateTimeFormat.h"
#include "ScopedSqlTransaction.h"
#include "dao/waybill/WaybillDetailDAO.h"

#include <stdexcept>
#include <string>

ModifyLeadSealVO::Wrapper WaybillLeadSealService::modifyLeadSeal(
	const ModifyLeadSealDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	const auto enterpriseId = payload.getEnterpriseId();
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}

	if (!dto)
	{
		throw std::invalid_argument("request body is required");
	}
	const std::string error = dto->validate();
	if (!error.empty())
	{
		throw std::invalid_argument(error);
	}

	const uint64_t waybillId = static_cast<uint64_t>(dto->waybillId.getValue(0));
	const std::string leadSealNumber = dto->leadSealNumber.getValue("");

	WaybillDetailDAO dao;
	ScopedSqlTransaction transaction(dao.getSqlSession());
	const PtrWaybillDetailDO waybill = dao.selectById(waybillId, enterpriseId, true);
	if (!waybill)
	{
		throw std::runtime_error("waybill not found");
	}
	// A cancelled waybill keeps its historical lead seal number
	if (waybill->getWaybillStatus() == 50)
	{
		throw std::invalid_argument(
			"waybill is cancelled, lead seal number can not be modified");
	}

	// The client may send the value it read before, reject a stale edit
	const std::string previous = dto->previousLeadSealNumber.getValue("");
	if (!previous.empty() && previous != waybill->getLeadSealNumber())
	{
		throw std::runtime_error(
			"lead seal number has been changed, please refresh the waybill");
	}

	const std::string now = SimpleDateTimeFormat::format();
	dao.updateLeadSealNumber(waybillId, enterpriseId, leadSealNumber, now);
	transaction.commit();

	auto result = ModifyLeadSealVO::createShared();
	result->waybillId = static_cast<v_uint64>(waybillId);
	result->leadSealNumber = leadSealNumber;
	result->updateTime = now;
	return result;
}
