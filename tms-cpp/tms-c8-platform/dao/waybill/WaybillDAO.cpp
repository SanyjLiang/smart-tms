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
#include "WaybillDAO.h"
#include "WaybillListMapper.h"

#include <string>

namespace
{
	// Escape the LIKE wildcards of the user input, '\' is the escape character
	std::string escapeLike(const std::string& text)
	{
		std::string escaped;
		escaped.reserve(text.size() + 8);
		for (const char ch : text)
		{
			if (ch == '\\' || ch == '%' || ch == '_')
			{
				escaped += '\\';
			}
			escaped += ch;
		}
		return escaped;
	}

	// The joined source of the waybill list
	constexpr const char* WAYBILL_SOURCE =
		"FROM t_waybill w "
		"LEFT JOIN t_shipper s ON s.shipper_id = w.shipper_id "
		"LEFT JOIN t_driver d ON d.driver_id = w.driver_id "
		"LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id "
		"LEFT JOIN t_fleet f ON f.fleet_id = w.fleet_id "
		"WHERE w.enterprise_id = ? ";
}

std::string WaybillDAO::buildQuery(const WaybillQuery::Wrapper& query,
	int64_t enterpriseId, SqlParams& params) const
{
	std::string sql = WAYBILL_SOURCE;
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	if (!query)
	{
		return sql;
	}

	const std::string waybillNumber = query->waybillNumber.getValue("");
	if (!waybillNumber.empty())
	{
		sql += "AND w.waybill_number LIKE ? ESCAPE '\\\\' ";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + escapeLike(waybillNumber) + "%");
	}

	const uint64_t orderId = query->orderId.getValue(0);
	if (orderId > 0)
	{
		sql += "AND w.order_id = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, orderId);
	}

	const uint64_t shipperId = query->shipperId.getValue(0);
	if (shipperId > 0)
	{
		sql += "AND w.shipper_id = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, shipperId);
	}

	const uint64_t driverId = query->driverId.getValue(0);
	if (driverId > 0)
	{
		sql += "AND w.driver_id = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
	}

	const uint64_t vehicleId = query->vehicleId.getValue(0);
	if (vehicleId > 0)
	{
		sql += "AND w.vehicle_id = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);
	}

	const uint64_t fleetId = query->fleetId.getValue(0);
	if (fleetId > 0)
	{
		sql += "AND w.fleet_id = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, fleetId);
	}

	const int32_t waybillStatus = query->waybillStatus.getValue(0);
	if (waybillStatus > 0)
	{
		sql += "AND w.waybill_status = ? ";
		SQLPARAMS_PUSH(params, "i", int32_t, waybillStatus);
	}

	const int32_t auditStatus = query->auditStatus.getValue(0);
	if (auditStatus > 0)
	{
		sql += "AND w.audit_status = ? ";
		SQLPARAMS_PUSH(params, "i", int32_t, auditStatus);
	}

	const int32_t payStatus = query->payStatus.getValue(0);
	if (payStatus > 0)
	{
		sql += "AND w.pay_status = ? ";
		SQLPARAMS_PUSH(params, "i", int32_t, payStatus);
	}

	const int32_t settleType = query->settleType.getValue(0);
	if (settleType > 0)
	{
		sql += "AND w.settle_type = ? ";
		SQLPARAMS_PUSH(params, "i", int32_t, settleType);
	}

	const int32_t settleMode = query->settleMode.getValue(0);
	if (settleMode > 0)
	{
		sql += "AND w.settle_mode = ? ";
		SQLPARAMS_PUSH(params, "i", int32_t, settleMode);
	}

	// The keyword matches the waybill number, the route or the shipper name
	const std::string keywords = query->keywords.getValue("");
	if (!keywords.empty())
	{
		const std::string pattern = "%" + escapeLike(keywords) + "%";
		sql += "AND (w.waybill_number LIKE ? ESCAPE '\\\\' "
			"OR w.route_name LIKE ? ESCAPE '\\\\' "
			"OR s.consignor LIKE ? ESCAPE '\\\\') ";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}

	const std::string startTime = query->startTime.getValue("");
	if (!startTime.empty())
	{
		sql += "AND w.create_time >= ? ";
		SQLPARAMS_PUSH(params, "s", std::string, startTime);
	}

	const std::string endTime = query->endTime.getValue("");
	if (!endTime.empty())
	{
		// The end date is inclusive, so the whole day is covered
		sql += "AND w.create_time < DATE_ADD(?, INTERVAL 1 DAY) ";
		SQLPARAMS_PUSH(params, "s", std::string, endTime);
	}

	return sql;
}

uint64_t WaybillDAO::count(const WaybillQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	const std::string where = buildQuery(query, enterpriseId, params);
	const std::string sql = "SELECT COUNT(*) " + where;
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrWaybillListDO> WaybillDAO::selectWithPage(
	const WaybillQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	const std::string where = buildQuery(query, enterpriseId, params);

	const std::string sql =
		"SELECT w.waybill_id, w.waybill_number, w.waybill_status, w.audit_status, "
		"w.order_id, w.shipper_id, s.consignor AS shipper_name, w.enterprise_id, "
		"w.order_type, w.driver_id, d.driver_name, d.telephone AS driver_telephone, "
		"w.vehicle_id, v.vehicle_number, w.fleet_id, f.fleet_name, "
		"w.receive_amount, w.payable_amount, w.salary_amount, w.car_cost_amount, "
		"w.paid_amount, w.profit_amount, w.pay_status, w.settle_type, w.settle_mode, "
		"w.route_name, w.distance, w.load_time, w.unload_time, w.complete_time, "
		"w.create_user_name, w.create_time, w.update_time " +
		where +
		"ORDER BY w.waybill_id DESC LIMIT ?, ?";

	const int64_t pageIndex = static_cast<int64_t>(query->pageIndex.getValue(1));
	const int64_t pageSize = static_cast<int64_t>(query->pageSize.getValue(10));
	SQLPARAMS_PUSH(params, "ll", int64_t, (pageIndex - 1) * pageSize);
	SQLPARAMS_PUSH(params, "ll", int64_t, pageSize);

	return sqlSession->executeQuery<PtrWaybillListDO>(sql, WaybillListMapper(), params);
}
