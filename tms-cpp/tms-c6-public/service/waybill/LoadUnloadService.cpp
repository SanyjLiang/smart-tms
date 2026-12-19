/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#include "LoadUnloadService.h"
#include "WaybillConverter.h"
#include "dao/hermir/ReadQuery.h"
#include "service/syslog/SyslogReport.h"
#include <cstdint>
#include <stdexcept>

LoadUnloadDetailDTO::Wrapper LoadUnloadService::addRecord(const LoadUnloadAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
	hermir::requireDatabase();
	if (!dto)
		throw std::invalid_argument("request body is required");
	dto->validate();
	const auto operatorId = std::stoll(payload.getId());
	const auto operatorName = payload.getUsername();
	if (operatorId <= 0 || operatorName.empty())
		throw std::invalid_argument("user is required");

	WaybillLoadUnloadDAO dao;
	int waybillStatus = 0;
	std::string leadSealNumber;
	if (!dao.selectWaybillStatus(dto->waybillId.getValue(0), waybillStatus, leadSealNumber))
		throw std::runtime_error("waybill not found");
	if (waybillStatus >= 30)
		throw std::invalid_argument("waybill is cut off, load / unload is not allowed");
	if (dao.countVoucherByType(dto->waybillId.getValue(0), dto->type.getValue(0)) > 0)
		throw std::invalid_argument("load / unload record of this type already exists");

	WaybillVoucherRow row;
	fillVoucherRow(dto, row);
	row.voucherId = dao.nextVoucherId();
	row.createUserId = static_cast<uint64_t>(operatorId);
	row.createUserName = operatorName;
	row.createUserType = 1;
	row.createUserTypeDesc = "\xE5\x91\x98\xE5\xB7\xA5";
	if (!dao.insertVoucher(row))
		throw std::runtime_error("load / unload record insert failed");

	reportWaybillOperateLog(syslogOperatorFromPayload(payload), static_cast<int64_t>(row.waybillId),
		"{\"record_id\":" + std::to_string(row.voucherId) + "}",
		SYSLOG_OPERATE_SAVE,
		ZH_WORDS_GETTER(row.type == 1 ? "syslog.operate.add-loading-record"
			: "syslog.operate.add-unloading-record"));

	auto detail = toLoadUnloadDetailDTO(row);
	detail->poundWeight = dto->poundWeight;
	return detail;
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::modifyRecord(const LoadUnloadModifyDTO::Wrapper& dto, const PayloadDTO& payload)
{
	hermir::requireDatabase();
	if (!dto)
		throw std::invalid_argument("request body is required");
	dto->validate();
	const auto operatorId = std::stoll(payload.getId());
	const auto operatorName = payload.getUsername();
	if (operatorId <= 0 || operatorName.empty())
		throw std::invalid_argument("user is required");

	WaybillLoadUnloadDAO dao;
	WaybillVoucherRow existing;
	dao.selectVoucher(static_cast<uint64_t>(dto->voucherId.getValue(0)), existing);
	if (existing.voucherId == 0)
		throw std::runtime_error("load / unload record not found");
	if (existing.waybillId != dto->waybillId.getValue(0))
		throw std::invalid_argument("load / unload record does not belong to the waybill");

	int waybillStatus = 0;
	std::string leadSealNumber;
	if (!dao.selectWaybillStatus(existing.waybillId, waybillStatus, leadSealNumber))
		throw std::runtime_error("waybill not found");
	if (waybillStatus >= 30)
		throw std::invalid_argument("waybill is cut off, load / unload is not allowed");

	WaybillVoucherRow row;
	fillVoucherRow(dto, row);
	row.voucherId = existing.voucherId;
	row.waybillId = existing.waybillId;
	row.type = existing.type;
	dao.updateVoucher(row);

	row.type = existing.type;
	auto detail = toLoadUnloadDetailDTO(row);
	detail->poundWeight = dto->poundWeight;

	reportWaybillOperateLog(syslogOperatorFromPayload(payload), static_cast<int64_t>(row.waybillId),
		"{\"record_id\":" + std::to_string(row.voucherId) + "}",
		SYSLOG_OPERATE_UPDATE,
		ZH_WORDS_GETTER("syslog.operate.modify-load-unload"));
	return detail;
}
