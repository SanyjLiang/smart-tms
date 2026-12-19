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
#include "WaybillRecordDAO.h"
#include "id/SnowFlake.h"
#include <cstdint>

uint64_t WaybillRecordDAO::addRecord(const WaybillRecordAddDTO::Wrapper& dto, WaybillVoucherDO& voucher)
{
	if (voucher.getType() != 1 && voucher.getType() != 2)
		return 0;

	sqlSession->beginTransaction();
	try
	{
		const auto employeeId = voucher.getCreateUserId();
		if (sqlSession->executeQueryNumerical("SELECT waybill_id FROM t_waybill WHERE waybill_id = ? AND waybill_status = 20 AND enterprise_id = (SELECT enterprise_id FROM t_employee WHERE employee_id = ? AND disabled_flag = 0 AND leave_flag = 0 AND deleted_flag = 0) LIMIT 1 FOR UPDATE", "%ll%ll", voucher.getWaybillId(), employeeId) != dto->waybillId.getValue(0))
		{
			sqlSession->rollbackTransaction();
			return 0;
		}
		if (sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_waybill_voucher WHERE waybill_id = ? AND type = ?", "%ll%i", voucher.getWaybillId(), voucher.getType()) != 0)
		{
			sqlSession->rollbackTransaction();
			return 0;
		}

		const std::string updateSql = voucher.getType() == 1
			? "UPDATE t_waybill SET load_pound_list_quantity = COALESCE(?, load_pound_list_quantity), load_time = ? WHERE waybill_id = ?"
			: "UPDATE t_waybill SET unload_pound_list_quantity = COALESCE(?, unload_pound_list_quantity), unload_time = ? WHERE waybill_id = ?";
		SqlParams updateParams;
		if (dto->poundWeight)
			SQLPARAMS_PUSH(updateParams, "d", double, dto->poundWeight.getValue(0));
		else
			SQLPARAMS_PUSH(updateParams, "nul", int, 1);
		SQLPARAMS_PUSH(updateParams, "dt", std::string, dto->operateTime.getValue(""));
		SQLPARAMS_PUSH(updateParams, "ll", int64_t, voucher.getWaybillId());
		if (sqlSession->executeUpdate(updateSql, updateParams) != 1)
		{
			const std::string verifySql = voucher.getType() == 1
				? "SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ? AND load_time = ? AND load_pound_list_quantity <=> COALESCE(?, load_pound_list_quantity)"
				: "SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ? AND unload_time = ? AND unload_pound_list_quantity <=> COALESCE(?, unload_pound_list_quantity)";
			SqlParams verifyParams;
			SQLPARAMS_PUSH(verifyParams, "ll", int64_t, voucher.getWaybillId());
			SQLPARAMS_PUSH(verifyParams, "dt", std::string, dto->operateTime.getValue(""));
			if (dto->poundWeight)
				SQLPARAMS_PUSH(verifyParams, "d", double, dto->poundWeight.getValue(0));
			else
				SQLPARAMS_PUSH(verifyParams, "nul", int, 1);
			if (sqlSession->executeQueryNumerical(verifySql, verifyParams) != 1)
			{
				sqlSession->rollbackTransaction();
				return 0;
			}
		}

		const auto rawRecordId = SnowFlake::getInstance()->nextId();
		const uint64_t recordId = rawRecordId & 0x7FFFFFFFFFFFFFFFULL;
		if (recordId == 0)
		{
			sqlSession->rollbackTransaction();
			return 0;
		}
		voucher.setWaybillVoucherId(recordId);
		const std::string insertSql = "INSERT INTO t_waybill_voucher (waybill_voucher_id, waybill_id, type, attachment, scene_attachment, pound_list_attachment, location, longitude, latitude, create_user_id, create_user_name, create_user_type, create_user_type_desc, create_time) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)";
		SqlParams insertParams;
		SQLPARAMS_PUSH(insertParams, "ull", uint64_t, voucher.getWaybillVoucherId());
		SQLPARAMS_PUSH(insertParams, "ll", int64_t, voucher.getWaybillId());
		SQLPARAMS_PUSH(insertParams, "i", int, voucher.getType());
		if (voucher.getAttachmentPtr()) SQLPARAMS_PUSH(insertParams, "s", std::string, voucher.getAttachment()); else SQLPARAMS_PUSH(insertParams, "nul", int, 1);
		if (voucher.getSceneAttachmentPtr()) SQLPARAMS_PUSH(insertParams, "s", std::string, voucher.getSceneAttachment()); else SQLPARAMS_PUSH(insertParams, "nul", int, 1);
		if (voucher.getPoundListAttachmentPtr()) SQLPARAMS_PUSH(insertParams, "s", std::string, voucher.getPoundListAttachment()); else SQLPARAMS_PUSH(insertParams, "nul", int, 1);
		if (voucher.getLocationPtr()) SQLPARAMS_PUSH(insertParams, "s", std::string, voucher.getLocation()); else SQLPARAMS_PUSH(insertParams, "nul", int, 1);
		if (voucher.getLongitudePtr()) SQLPARAMS_PUSH(insertParams, "d", double, voucher.getLongitude()); else SQLPARAMS_PUSH(insertParams, "nul", int, 1);
		if (voucher.getLatitudePtr()) SQLPARAMS_PUSH(insertParams, "d", double, voucher.getLatitude()); else SQLPARAMS_PUSH(insertParams, "nul", int, 1);
		SQLPARAMS_PUSH(insertParams, "ll", int64_t, voucher.getCreateUserId());
		SQLPARAMS_PUSH(insertParams, "s", std::string, voucher.getCreateUserName());
		SQLPARAMS_PUSH(insertParams, "i", int, voucher.getCreateUserType());
		SQLPARAMS_PUSH(insertParams, "s", std::string, voucher.getCreateUserTypeDesc());
		SQLPARAMS_PUSH(insertParams, "dt", std::string, voucher.getCreateTime());
		if (sqlSession->executeUpdate(insertSql, insertParams) != 1)
		{
			sqlSession->rollbackTransaction();
			return 0;
		}
		sqlSession->commitTransaction();
		return recordId;
	}
	catch (...)
	{
		sqlSession->rollbackTransaction();
		throw;
	}
}
