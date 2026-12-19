/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#include "WaybillCostDAO.h"
#include "WaybillCostMapper.h"
#include "WaybillReceiveCostMapper.h"

#include <string>

namespace
{
	// Explicit column list, never use select *
	constexpr const char* COST_COLUMNS =
		"waybill_cost_id, waybill_id, cost_item_id, cost_item_type, cost_item_category, "
		"cost_item_name, cost_amount, paid_cost_amount, remark, create_time, update_time ";

	constexpr const char* RECEIVE_COST_COLUMNS =
		"waybill_receive_cost_id, waybill_id, cost_item_id, cost_item_type, cost_item_category, "
		"cost_item_name, cost_amount, remark, create_time, update_time ";
}

std::list<PtrWaybillCostDO> WaybillCostDAO::selectCosts(uint64_t waybillId)
{
	const std::string sql =
		"SELECT " + std::string(COST_COLUMNS) +
		"FROM t_waybill_cost WHERE waybill_id = ? ORDER BY waybill_cost_id ASC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeQuery<PtrWaybillCostDO>(sql, WaybillCostMapper(), params);
}

std::list<PtrWaybillReceiveCostDO> WaybillCostDAO::selectReceiveCosts(uint64_t waybillId)
{
	const std::string sql =
		"SELECT " + std::string(RECEIVE_COST_COLUMNS) +
		"FROM t_waybill_receive_cost WHERE waybill_id = ? "
		"ORDER BY waybill_receive_cost_id ASC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeQuery<PtrWaybillReceiveCostDO>(
		sql, WaybillReceiveCostMapper(), params);
}

bool WaybillCostDAO::existsWaybill(uint64_t waybillId, int64_t enterpriseId)
{
	const std::string sql =
		"SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ? AND enterprise_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	return sqlSession->executeQueryNumerical(sql, params) > 0;
}

int WaybillCostDAO::updateCostItem(uint64_t waybillId, uint64_t waybillCostId,
	double costAmount, const std::string& remark, const std::string& updateTime)
{
	// The waybill ID is part of the condition so a foreign item is never updated
	const std::string sql =
		"UPDATE t_waybill_cost SET cost_amount = ?, remark = ?, update_time = ? "
		"WHERE waybill_cost_id = ? AND waybill_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, costAmount);
	SQLPARAMS_PUSH(params, "s", std::string, remark);
	SQLPARAMS_PUSH(params, "s", std::string, updateTime);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillCostId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}

int WaybillCostDAO::updateReceiveCostItem(uint64_t waybillId,
	uint64_t waybillReceiveCostId, double costAmount, const std::string& remark,
	const std::string& updateTime)
{
	const std::string sql =
		"UPDATE t_waybill_receive_cost SET cost_amount = ?, remark = ?, update_time = ? "
		"WHERE waybill_receive_cost_id = ? AND waybill_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, costAmount);
	SQLPARAMS_PUSH(params, "s", std::string, remark);
	SQLPARAMS_PUSH(params, "s", std::string, updateTime);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillReceiveCostId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}

int WaybillCostDAO::updateWaybillTotals(uint64_t waybillId, double payableAmount,
	double receiveAmount, double profitAmount, const std::string& updateTime)
{
	const std::string sql =
		"UPDATE t_waybill SET payable_amount = ?, receive_amount = ?, profit_amount = ?, "
		"update_time = ? WHERE waybill_id = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, payableAmount);
	SQLPARAMS_PUSH(params, "d", double, receiveAmount);
	SQLPARAMS_PUSH(params, "d", double, profitAmount);
	SQLPARAMS_PUSH(params, "s", std::string, updateTime);
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}
