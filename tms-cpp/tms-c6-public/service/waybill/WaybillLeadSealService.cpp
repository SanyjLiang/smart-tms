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
#include "WaybillLeadSealService.h"
#include "dao/hermir/ReadQuery.h"
#include "dao/waybill/WaybillLoadUnloadDAO.h"
#include "service/syslog/SyslogReport.h"
#include "SimpleDateTimeFormat.h"
#include <stdexcept>

ModifyLeadSealVO::Wrapper WaybillLeadSealService::modifyLeadSeal(const ModifyLeadSealDTO::Wrapper& dto, const PayloadDTO& payload)
{
	hermir::requireDatabase();
	if (!dto)
		throw std::invalid_argument("request body is required");
	dto->validate();

	WaybillLoadUnloadDAO dao;
	int waybillStatus = 0;
	std::string currentLeadSealNumber;
	if (!dao.selectWaybillStatus(dto->waybillId.getValue(0), waybillStatus, currentLeadSealNumber))
		throw std::runtime_error("waybill not found");
	if (waybillStatus == 50)
		throw std::invalid_argument("waybill is cancelled, lead seal number can not be modified");
	if (dto->previousLeadSealNumber && !dto->previousLeadSealNumber->empty()
		&& dto->previousLeadSealNumber.getValue("") != currentLeadSealNumber)
		throw std::runtime_error("lead seal number has been changed, please refresh the waybill");

	const std::string updateTime = SimpleDateTimeFormat::format();
	dao.updateLeadSealNumber(dto->waybillId.getValue(0), dto->leadSealNumber.getValue(""), updateTime);

	reportWaybillOperateLog(syslogOperatorFromPayload(payload), static_cast<int64_t>(dto->waybillId.getValue(0)),
		"{\"waybill_id\":" + std::to_string(dto->waybillId.getValue(0)) + "}",
		SYSLOG_OPERATE_UPDATE,
		ZH_WORDS_GETTER("syslog.operate.modify-seal-number"));

	auto result = ModifyLeadSealVO::createShared();
	result->waybillId = dto->waybillId;
	result->leadSealNumber = dto->leadSealNumber;
	result->updateTime = updateTime;
	return result;
}
