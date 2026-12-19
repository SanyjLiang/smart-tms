#include "stdafx.h"
#include "WaybillDAO.h"
#include "WaybillMapper.h"
#include "CostItemMapper.h"
#include "WaybillReceiveCostMapper.h"
#include "WaybillCostMapper.h"
#include "StringColumnMapper.h"
#include "WaybillListMapper.h"



PtrWaybillDO WaybillDAO::selectWaybill(int64_t waybillId, int64_t enterpriseId)
{
	std::string sql =
		"SELECT waybill_id, waybill_number, shipper_id, enterprise_id, vehicle_id, "
		"       waybill_status, receive_amount, payable_amount "
		"FROM t_waybill "
		"WHERE waybill_id = ? AND enterprise_id = ?";
	return sqlSession->executeQueryOne<PtrWaybillDO>(
		sql, WaybillMapper(), "%ll%ll", waybillId, enterpriseId);
}

std::string WaybillDAO::selectShipperShortName(int64_t shipperId, int64_t enterpriseId)
{
	std::string sql =
		"SELECT short_name FROM t_shipper "
		"WHERE shipper_id = ? AND enterprise_id = ? AND deleted_flag = 0";
	return sqlSession->executeQueryOne<std::string>(
		sql, StringColumnMapper("short_name"), "%ll%ll", shipperId, enterpriseId);
}

std::string WaybillDAO::selectVehicleNumber(int64_t vehicleId, int64_t enterpriseId)
{
	std::string sql =
		"SELECT vehicle_number FROM t_vehicle "
		"WHERE vehicle_id = ? AND enterprise_id = ?";
	return sqlSession->executeQueryOne<std::string>(
		sql, StringColumnMapper("vehicle_number"), "%ll%ll", vehicleId, enterpriseId);
}


std::list<PtrCostItemDO> WaybillDAO::selectCostItems(int costItemType)
{
	std::string sql =
		"SELECT cost_item_id, name, seq, type, category, deleted_flag "
		"FROM t_cost_item "
		"WHERE type = ? AND deleted_flag = 0 "
		"ORDER BY seq, cost_item_id";
	SqlParams params;
	SQLPARAMS_PUSH(params, "i", int, costItemType);
	return sqlSession->executeQuery<PtrCostItemDO>(sql, CostItemMapper(), params);
}

std::list<PtrWaybillReceiveCostDO> WaybillDAO::selectReceiveCosts(int64_t waybillId)
{
	std::string sql =
		"SELECT waybill_receive_cost_id, waybill_id, cost_item_id, cost_item_type, "
		"       cost_item_category, cost_item_name, cost_amount, "
		"       remark, create_time, update_time "
		"FROM t_waybill_receive_cost "
		"WHERE waybill_id = ? ORDER BY cost_item_id";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	//sql使用给定的 params 查询到具体数据，
	//会查到好多行数据，每一行创建一个和mapper绑定一起
	//把每行的mapper组装成了WaybillReceiveCostDO
	return sqlSession->executeQuery<PtrWaybillReceiveCostDO>(sql, WaybillReceiveCostMapper(), params);
}

std::list<PtrWaybillCostDO> WaybillDAO::selectPayableCosts(int64_t waybillId)
{
	std::string sql =
		"SELECT waybill_cost_id, waybill_id, cost_item_id, cost_item_type, "
		"       cost_item_category, cost_item_name, cost_amount, paid_cost_amount, "
		"       remark, create_time, update_time "
		"FROM t_waybill_cost "
		"WHERE waybill_id = ? ORDER BY cost_item_id";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	return sqlSession->executeQuery<PtrWaybillCostDO>(sql, WaybillCostMapper(), params);
}

int WaybillDAO::countPathByType(const std::string& waybillId, int type)
{
	std::string sql = "SELECT COUNT(*) FROM t_waybill_path WHERE waybill_id = ? AND `type` = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, waybillId);
	SQLPARAMS_PUSH(params, "i", int, type);
	return static_cast<int>(sqlSession->executeQueryNumerical(sql, params));
}


bool WaybillDAO::finishWaybill(int64_t waybillId, int64_t enterpriseId, const std::string& completeTime)
{
	std::string sql =
		"UPDATE t_waybill SET complete_time = ?, waybill_status = 30 "
		"WHERE waybill_id = ? AND enterprise_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "dt", std::string, completeTime);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	return sqlSession->executeUpdate(sql, params) == 1;
}
namespace {
	// The WHERE fragment shared by the list queries, it keeps the total count
	// and the page data on exactly the same conditions
	std::string buildListCondition(const WaybillListQuery::Wrapper& query,
		int64_t enterpriseId, SqlParams& params)
	{
		// Enterprise isolation, t_waybill has no deleted_flag column
		std::string where = " WHERE w.enterprise_id = ?";
		SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

		if (query->waybillNumber && !query->waybillNumber->empty())
		{
			where += " AND w.waybill_number LIKE CONCAT('%',?,'%')";
			SQLPARAMS_PUSH(params, "s", std::string, query->waybillNumber.getValue(""));
		}
		if (query->keywords && !query->keywords->empty())
		{
			where += " AND w.waybill_number LIKE CONCAT('%',?,'%')";
			SQLPARAMS_PUSH(params, "s", std::string, query->keywords.getValue(""));
		}
		if (query->orderId && query->orderId.getValue(0) > 0)
		{
			where += " AND w.order_id = ?";
			SQLPARAMS_PUSH(params, "ll", int64_t, query->orderId.getValue(0));
		}
		if (query->shipperId && query->shipperId.getValue(0) > 0)
		{
			where += " AND w.shipper_id = ?";
			SQLPARAMS_PUSH(params, "ll", int64_t, query->shipperId.getValue(0));
		}
		if (query->driverId && query->driverId.getValue(0) > 0)
		{
			where += " AND w.driver_id = ?";
			SQLPARAMS_PUSH(params, "ll", int64_t, query->driverId.getValue(0));
		}
		if (query->vehicleId && query->vehicleId.getValue(0) > 0)
		{
			where += " AND w.vehicle_id = ?";
			SQLPARAMS_PUSH(params, "ll", int64_t, query->vehicleId.getValue(0));
		}
		if (query->fleetId && query->fleetId.getValue(0) > 0)
		{
			where += " AND w.fleet_id = ?";
			SQLPARAMS_PUSH(params, "ll", int64_t, query->fleetId.getValue(0));
		}
		if (query->waybillStatus && query->waybillStatus.getValue(0) > 0)
		{
			where += " AND w.waybill_status = ?";
			SQLPARAMS_PUSH(params, "i", int32_t, query->waybillStatus.getValue(0));
		}
		if (query->auditStatus && query->auditStatus.getValue(0) > 0)
		{
			where += " AND w.audit_status = ?";
			SQLPARAMS_PUSH(params, "i", int32_t, query->auditStatus.getValue(0));
		}
		if (query->payStatus && query->payStatus.getValue(0) > 0)
		{
			where += " AND w.pay_status = ?";
			SQLPARAMS_PUSH(params, "i", int32_t, query->payStatus.getValue(0));
		}
		if (query->settleType && query->settleType.getValue(0) > 0)
		{
			where += " AND w.settle_type = ?";
			SQLPARAMS_PUSH(params, "i", int32_t, query->settleType.getValue(0));
		}
		if (query->settleMode && query->settleMode.getValue(0) > 0)
		{
			where += " AND w.settle_mode = ?";
			SQLPARAMS_PUSH(params, "i", int32_t, query->settleMode.getValue(0));
		}
		if (query->startTime && !query->startTime->empty())
		{
			where += " AND w.create_time >= ?";
			SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
		}
		if (query->endTime && !query->endTime->empty())
		{
			// The end time is a day, so the whole day is included
			where += " AND w.create_time < DATE_ADD(?, INTERVAL 1 DAY)";
			SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
		}
		return where;
	}
}

// Total row count of the waybill list
uint64_t WaybillDAO::count(const WaybillListQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	std::string sql = "SELECT COUNT(DISTINCT w.waybill_id) FROM t_waybill w "
		"LEFT JOIN t_shipper s ON s.shipper_id = w.shipper_id AND s.deleted_flag = 0 "
		"LEFT JOIN t_driver d ON d.driver_id = w.driver_id AND d.deleted_flag = 0 "
		"LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id AND v.deleted_flag = 0 "
		"LEFT JOIN t_fleet f ON f.fleet_id = w.fleet_id AND f.deleted_flag = 0";
	sql += buildListCondition(query, enterpriseId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

// Paged data of the waybill list
std::list<PtrWaybillListRow> WaybillDAO::selectWithPage(const WaybillListQuery::Wrapper& query,
	int64_t enterpriseId, uint64_t offset, uint64_t limit)
{
	SqlParams params;
	std::string sql =
		"SELECT w.waybill_id, w.waybill_number, w.waybill_status, w.audit_status, "
		"w.order_id, w.shipper_id, IFNULL(s.consignor,'') AS shipper_name, w.enterprise_id, "
		"w.order_type, w.driver_id, IFNULL(d.driver_name,'') AS driver_name, "
		"IFNULL(d.telephone,'') AS driver_telephone, "
		"w.vehicle_id, IFNULL(v.vehicle_number,'') AS vehicle_number, "
		"w.fleet_id, IFNULL(f.fleet_name,'') AS fleet_name, "
		"w.receive_amount, w.payable_amount, w.salary_amount, w.car_cost_amount, "
		"w.paid_amount, w.profit_amount, w.pay_status, w.settle_type, w.settle_mode, "
		"w.route_name, w.distance, w.load_time, w.unload_time, w.complete_time, "
		"w.create_user_name, w.create_time, w.update_time "
		"FROM t_waybill w "
		"LEFT JOIN t_shipper s ON s.shipper_id = w.shipper_id AND s.deleted_flag = 0 "
		"LEFT JOIN t_driver d ON d.driver_id = w.driver_id AND d.deleted_flag = 0 "
		"LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id AND v.deleted_flag = 0 "
		"LEFT JOIN t_fleet f ON f.fleet_id = w.fleet_id AND f.deleted_flag = 0";
	sql += buildListCondition(query, enterpriseId, params);
	sql += " ORDER BY w.create_time DESC, w.waybill_id DESC LIMIT ?,?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
	SQLPARAMS_PUSH(params, "ull", uint64_t, limit);
	return sqlSession->executeQuery<PtrWaybillListRow>(sql, WaybillListMapper(), params);
}



bool WaybillDAO::existsWaybill(int64_t waybillId, int64_t enterpriseId)
{
	std::string sql = "SELECT COUNT(*) FROM t_waybill WHERE waybill_id = ? AND enterprise_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	return sqlSession->executeQueryNumerical(sql, params) > 0;
}

int WaybillDAO::updateCostItem(int64_t waybillId, int64_t waybillCostId, double amount,
	const std::string& remark, const std::string& now)
{
	std::string sql =
		"UPDATE t_waybill_cost SET cost_amount = ?, remark = ?, update_time = ? "
		"WHERE waybill_cost_id = ? AND waybill_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, amount);
	SQLPARAMS_PUSH(params, "s", std::string, remark);
	SQLPARAMS_PUSH(params, "dt", std::string, now);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillCostId);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}

int WaybillDAO::updateReceiveCostItem(int64_t waybillId, int64_t waybillReceiveCostId, double amount,
	const std::string& remark, const std::string& now)
{
	std::string sql =
		"UPDATE t_waybill_receive_cost SET cost_amount = ?, remark = ?, update_time = ? "
		"WHERE waybill_receive_cost_id = ? AND waybill_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, amount);
	SQLPARAMS_PUSH(params, "s", std::string, remark);
	SQLPARAMS_PUSH(params, "dt", std::string, now);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillReceiveCostId);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}

int WaybillDAO::updateWaybillTotals(int64_t waybillId, double payableAmount, double receiveAmount,
	double profitAmount, const std::string& now)
{
	std::string sql =
		"UPDATE t_waybill SET payable_amount = ?, receive_amount = ?, profit_amount = ?, "
		"       paid_amount = (SELECT IFNULL(SUM(paid_cost_amount),0) FROM t_waybill_cost WHERE waybill_id = ?), "
		"       update_time = ? "
		"WHERE waybill_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, payableAmount);
	SQLPARAMS_PUSH(params, "d", double, receiveAmount);
	SQLPARAMS_PUSH(params, "d", double, profitAmount);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	SQLPARAMS_PUSH(params, "dt", std::string, now);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	return sqlSession->executeUpdate(sql, params);
}

void WaybillDAO::beginTransaction() { sqlSession->beginTransaction(); }
void WaybillDAO::commitTransaction() { sqlSession->commitTransaction(); }
void WaybillDAO::rollbackTransaction() { sqlSession->rollbackTransaction(); }
