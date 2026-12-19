#include "stdafx.h"
#include "LoadingUnloadingMapper.h"
#include "WayBillDAO.h"
#include "WayBillDetailMapper.h"
#include "WaybillNumberMapper.h"

std::list<WaybillDetailDO> WayBillDAO::GetWayBillDetailById(long long waybillId)
{
	// The loading/unloading places are read with scalar sub queries so that
	// one waybill never produces duplicated rows when it has several paths.
	string sql =
		"SELECT w.waybill_id, w.order_id, s.short_name, w.business_date, "
		"w.settle_mode, w.settle_type, d.driver_name, v.vehicle_number, "
		"w.audit_status, w.waybill_status, "
		"(SELECT p.address FROM t_waybill_path p WHERE p.waybill_id = w.waybill_number AND p.type = 1 ORDER BY p.waybill_path_id DESC LIMIT 1), "
		"(SELECT p.address FROM t_waybill_path p WHERE p.waybill_id = w.waybill_number AND p.type = 2 ORDER BY p.waybill_path_id DESC LIMIT 1), "
		"w.receive_amount, w.create_user_name, w.create_time "
		"FROM t_waybill w "
		"LEFT JOIN t_shipper s ON s.shipper_id = w.shipper_id "
		"LEFT JOIN t_driver d ON d.driver_id = w.driver_id "
		"LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id "
		"WHERE w.waybill_id = ?";

	SqlParams params;
	params.push_back(SqlParam("ll", std::make_shared<int64_t>(waybillId)));

	return sqlSession->executeQuery<WaybillDetailDO>(sql, WayBillDetailMapper(), params);
}

string WayBillDAO::GetWaybillNumberById(long long waybillId)
{
	string sql = "SELECT waybill_number FROM t_waybill WHERE waybill_id = ?";

	SqlParams params;
	params.push_back(SqlParam("ll", std::make_shared<int64_t>(waybillId)));

	auto rows = sqlSession->executeQuery<string>(sql, WaybillNumberMapper(), params);
	if (rows.empty())
	{
		return "";
	}
	return rows.front();
}

std::list<LoadingUnloadingDO> WayBillDAO::GetLoadingUnloadingByNumber(const string& waybillNumber)
{
	// t_waybill_path.waybill_id is varchar and stores the waybill number
	string sql =
		"SELECT waybill_path_id, type, address, contact_name, contact_phone, update_time "
		"FROM t_waybill_path WHERE waybill_id = ? "
		"ORDER BY type, waybill_path_id";

	SqlParams params;
	params.push_back(SqlParam("s", std::make_shared<string>(waybillNumber)));

	return sqlSession->executeQuery<LoadingUnloadingDO>(sql, LoadingUnloadingMapper(), params);
}