/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:40:00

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

#include <string>

namespace
{
	// Explicit column list, never use select *
	constexpr const char* VOUCHER_COLUMNS =
		"waybill_voucher_id, waybill_id, type, attachment, scene_attachment, "
		"pound_list_attachment, location, longitude, latitude, create_time ";
}

std::list<PtrWaybillVoucherDO> WaybillVoucherDAO::selectByWaybillId(
	uint64_t waybillId, bool filterType, int32_t type)
{
	std::string sql =
		"SELECT " + std::string(VOUCHER_COLUMNS) +
		"FROM t_waybill_voucher WHERE waybill_id = ?";
	if (filterType)
	{
		sql += " AND type = ?";
	}
	sql += " ORDER BY create_time DESC, waybill_voucher_id DESC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	if (filterType)
	{
		SQLPARAMS_PUSH(params, "i", int32_t, type);
	}
	return sqlSession->executeQuery<PtrWaybillVoucherDO>(
		sql, WaybillVoucherMapper(), params);
}

PtrWaybillVoucherDO WaybillVoucherDAO::selectById(uint64_t waybillVoucherId)
{
	const std::string sql =
		"SELECT " + std::string(VOUCHER_COLUMNS) +
		"FROM t_waybill_voucher WHERE waybill_voucher_id = ? LIMIT 1";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillVoucherId);
	return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(
		sql, WaybillVoucherMapper(), params);
}
