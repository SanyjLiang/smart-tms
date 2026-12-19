/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/29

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
#include "WaybillRecordService.h"
#include "dao/Re/WaybillRecordDAO.h"
#include "service/syslog/SyslogReport.h"
#include <cstdint>
#include <stdexcept>

uint64_t WaybillRecordService::addRecord(const WaybillRecordAddDTO::Wrapper& dto, int type, const PayloadDTO& payload)
{
	const auto creatorId = std::stoll(payload.getId());
	const auto creatorName = payload.getUsername();
	if (creatorId <= 0 || creatorName.empty())
		return 0;
	WaybillVoucherDO voucher;
	voucher.setWaybillId(dto->waybillId.getValue(0));
	voucher.setType(type);
	if (dto->attachment) voucher.setAttachment(dto->attachment.getValue(""));
	if (dto->sceneAttachment) voucher.setSceneAttachment(dto->sceneAttachment.getValue(""));
	if (dto->poundListAttachment) voucher.setPoundListAttachment(dto->poundListAttachment.getValue(""));
	if (dto->location) voucher.setLocation(dto->location.getValue(""));
	if (dto->longitude) voucher.setLongitude(dto->longitude.getValue(0));
	if (dto->latitude) voucher.setLatitude(dto->latitude.getValue(0));
	voucher.setCreateUserId(creatorId);
	voucher.setCreateUserName(creatorName);
	voucher.setCreateUserType(1);
	voucher.setCreateUserTypeDesc("\xE5\x91\x98\xE5\xB7\xA5");
	voucher.setCreateTime(dto->operateTime.getValue(""));
	const auto recordId = WaybillRecordDAO().addRecord(dto, voucher);
	if (recordId > 0)
	{
		// Report the new loading/unloading record to the syslog service (side channel)
		// type: 1 loading record, 2 unloading record
		const int waybillId = static_cast<int>(dto->waybillId.getValue(0));
		reportWaybillOperateLog(syslogOperatorFromPayload(payload), waybillId,
			"{\"record_id\":" + std::to_string(recordId) + "}",
			SYSLOG_OPERATE_SAVE,
			ZH_WORDS_GETTER(type == 1 ? "syslog.operate.add-loading-record"
				: "syslog.operate.add-unloading-record"));
	}
	return recordId;
}
