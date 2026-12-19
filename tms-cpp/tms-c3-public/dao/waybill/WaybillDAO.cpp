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
#include "WaybillDAO.h"
#include "WaybillMapper.h"
#include "WaybillDetailMapper.h"
#include "SimpleDateTimeFormat.h"


namespace
{
	// t_waybill.waybill_status = 50 means the waybill is canceled
	const int32_t WAYBILL_STATUS_CANCELED = 50;
}

PtrWaybillDO WaybillDAO::selectStatusById(uint64_t waybillId)
{
	// Only the columns needed by the caller are selected, SELECT * is not allowed
	std::string sql = "SELECT waybill_id,waybill_status FROM t_waybill WHERE waybill_id=?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);

	return sqlSession->executeQueryOne<PtrWaybillDO>(sql, WaybillStatusMapper(), params);
}

PtrWaybillDO WaybillDAO::selectDetailById(uint64_t waybillId)
{
	// The column order must be kept in sync with WaybillDetailMapper
	const std::string sql =
		"SELECT waybill_id,waybill_number,waybill_status,order_id,order_type,"
		"lead_seal_number,container_number,driver_id,vehicle_id,fleet_id,"
		"receive_amount,payable_amount,paid_amount,load_pound_list_quantity,"
		"unload_pound_list_quantity,sign_pound_list_quantity,remark,load_time,"
		"unload_time,create_user_name,create_time,route_name "
		"FROM t_waybill WHERE waybill_id=?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);

	return sqlSession->executeQueryOne<PtrWaybillDO>(sql, WaybillDetailMapper(), params);
}

uint64_t WaybillDAO::countByWaybillId(uint64_t waybillId)
{
	const char* sql = "SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeQueryNumerical(sql, params);
}

uint64_t WaybillDAO::countEditableByWaybillId(uint64_t waybillId)
{
	// The status condition is pushed down to SQL so that the check and the
	// insert can not be interleaved by a concurrent update
	const char* sql = "SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ? AND waybill_status <> ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	SQLPARAMS_PUSH(params, "i", int32_t, WAYBILL_STATUS_CANCELED);
	return sqlSession->executeQueryNumerical(sql, params);
}
int WaybillDAO::updateLeadSealNumber(uint64_t waybillId, const std::string& leadSealNumber)
{
	const std::string sql =
		"UPDATE t_waybill SET lead_seal_number = ?, update_time = ? WHERE waybill_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, leadSealNumber);
	SQLPARAMS_PUSH(params, "dt", std::string, SimpleDateTimeFormat::format());
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}

int WaybillDAO::updateLoadUnloadInfo(uint64_t waybillId, int32_t type,
	const std::string& operateTime, double poundWeight)
{
	// A loading record and an unloading record share the same waybill row, the
	// column set only depends on the voucher type. The column names are chosen
	// here from constants, they are never taken from the request, so building
	// the statement with a branch is safe.
	const bool isLoading = (type == 1 || type == 101);
	const std::string sql = isLoading
		? "UPDATE t_waybill SET load_time = ?, load_pound_list_quantity = ?, update_time = ? WHERE waybill_id = ?"
		: "UPDATE t_waybill SET unload_time = ?, unload_pound_list_quantity = ?, update_time = ? WHERE waybill_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "dt", std::string, operateTime);
	SQLPARAMS_PUSH(params, "d", double, poundWeight);
	SQLPARAMS_PUSH(params, "dt", std::string, SimpleDateTimeFormat::format());
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}
