/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/27 20:15:00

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
#include "WaybillVoucherDAO.h"
#include "WaybillVoucherMapper.h"

namespace
{
	// The column list must be kept in sync with the result mapper
	const char* VOUCHER_COLUMNS =
		"waybill_voucher_id,waybill_id,type,attachment,scene_attachment,"
		"pound_list_attachment,location,longitude,latitude,adcode,"
		"create_user_id,create_user_name,create_user_type,create_user_type_desc,create_time";
}

uint64_t WaybillVoucherDAO::countByWaybillId(uint64_t waybillId)
{
	std::string sql = "SELECT COUNT(*) FROM t_waybill_voucher WHERE waybill_id=?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);

	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<WaybillVoucherDO> WaybillVoucherDAO::selectByWaybillId(uint64_t waybillId, bool filterType, int32_t type)
{
	// Explicit column list is required, SELECT * would break the result mapper
	std::string sql = "SELECT waybill_voucher_id,waybill_id,type,attachment,scene_attachment,"
		"pound_list_attachment,location,longitude,latitude,adcode,create_user_name,create_time "
		"FROM t_waybill_voucher WHERE waybill_id=?";
	if (filterType)
	{
		sql += " AND type=?";
	}
	sql += " ORDER BY create_time DESC,waybill_voucher_id DESC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	if (filterType)
	{
		SQLPARAMS_PUSH(params, "i", int32_t, type);
	}

	return sqlSession->executeQuery<WaybillVoucherDO>(sql, WaybillVoucherMapper(), params);
}

uint64_t WaybillVoucherDAO::countByWaybillIdAndType(uint64_t waybillId, int32_t type)
{
	const std::string sql =
		"SELECT COUNT(*) FROM t_waybill_voucher WHERE waybill_id = ? AND type = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	SQLPARAMS_PUSH(params, "i", int32_t, type);
	return sqlSession->executeQueryNumerical(sql, params);
}

int WaybillVoucherDAO::insertVoucher(const WaybillVoucherDO& data)
{
	// insert() throws when the primary key is empty, so the caller must assign it first
	return insert(data);
}

PtrWaybillVoucherDO WaybillVoucherDAO::selectById(uint64_t waybillVoucherId)
{
	std::string sql = "SELECT ";
	sql += VOUCHER_COLUMNS;
	sql += " FROM t_waybill_voucher WHERE waybill_voucher_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillVoucherId);
	return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(sql, PtrWaybillVoucherMapper(), params);
}
int WaybillVoucherDAO::updateVoucher(const WaybillVoucherDO& data)
{
	// update() 靠 DO 元数据生成 "UPDATE ... SET 已赋值字段 WHERE 主键"
	return update(data);
}
