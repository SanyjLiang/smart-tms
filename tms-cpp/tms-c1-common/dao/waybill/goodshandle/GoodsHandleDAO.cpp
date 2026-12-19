#include "stdafx.h"
#include "GoodsHandleDAO.h"
#include "GoodsHandleMapper.h"

#include <string>

namespace
{
	// Column list of the load / unload voucher, kept in one place
	const char* VOUCHER_COLUMNS =
		"waybill_voucher_id, waybill_id, `type`, attachment, scene_attachment, "
		"pound_list_attachment, location, longitude, latitude, create_time";
}

// Build the WHERE clause of the load / unload record list query
std::string HandleRecordDAO::queryListConditionBuilder(const GoodsHandleRecordListQuery::Wrapper& query, SqlParams& params)
{
	std::stringstream sqlCondition;
	sqlCondition << " WHERE 1=1";
	if (query->waybillId)
	{
		sqlCondition << " AND `waybill_id` = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, query->waybillId.getValue(0));
	}
	if (query->type)
	{
		sqlCondition << " AND `type` = ? ";
		SQLPARAMS_PUSH(params, "i", int32_t, query->type.getValue(0));
	}
	return sqlCondition.str();
}

// Build the WHERE clause of the load / unload record detail query
std::string HandleRecordDAO::queryDetailConditionBuilder(const GoodsHandleRecordDetailQuery::Wrapper& query, SqlParams& params)
{
	std::stringstream sqlCondition;
	sqlCondition << " WHERE 1=1";
	if (query->voucherId)
	{
		sqlCondition << " AND `waybill_voucher_id` = ? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, query->voucherId.getValue(0));
	}
	return sqlCondition.str();
}

// Query the load / unload records of one waybill, the type filter is optional
std::list<PtrWaybillVoucherDO> HandleRecordDAO::selectWaybillVoucherListWithCondition(const GoodsHandleRecordListQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql = std::string("SELECT ") + VOUCHER_COLUMNS + " FROM t_waybill_voucher ";
	sql += queryListConditionBuilder(query, params);
	sql += " ORDER BY create_time DESC, waybill_voucher_id DESC";
	return sqlSession->executeQuery<PtrWaybillVoucherDO>(sql, PtrWaybillVoucherDetailMapper(), params);
}

// Query one load / unload record by its voucher id
PtrWaybillVoucherDO HandleRecordDAO::selectWaybillVoucherWithCondition(const GoodsHandleRecordDetailQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql = std::string("SELECT ") + VOUCHER_COLUMNS + " FROM t_waybill_voucher ";
	sql += queryDetailConditionBuilder(query, params);
	sql += " LIMIT 1";
	return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(sql, PtrWaybillVoucherDetailMapper(), params);
}

// Query the waybill that owns the voucher, only the pound weight columns are used
PtrWaybillDO HandleRecordDAO::selectWaybillById(int64_t waybillId)
{
	SqlParams params;
	std::string sql =
		"SELECT waybill_id, load_pound_list_quantity, unload_pound_list_quantity "
		"FROM t_waybill WHERE waybill_id = ? LIMIT 1";
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	return sqlSession->executeQueryOne<PtrWaybillDO>(sql, PtrWaybillNodeMapper(), params);
}
