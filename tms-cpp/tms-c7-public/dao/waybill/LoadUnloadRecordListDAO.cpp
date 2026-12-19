#include "stdafx.h"
#include "LoadUnloadRecordListDAO.h"
#include "LoadUnloadRecordListMapper.h"

std::list<PtrWaybillVoucherDO> LoadUnloadRecordListDAO::selectRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	
	string sql = "SELECT waybill_voucher_id, type, location, create_time "
		"FROM t_waybill_voucher WHERE 1=1";
	SqlParams params;

	if (query->waybillId)
	{
		sql += " AND waybill_id = ?";
		SQLPARAMS_PUSH(params, "ll", int64_t, query->waybillId.getValue(0));
	}
	if (query->type)
	{
		sql += " AND type = ?";
		SQLPARAMS_PUSH(params, "i", int32_t, query->type.getValue(0));
	}

	sql += " ORDER BY create_time DESC, waybill_voucher_id DESC LIMIT 100";
	return sqlSession->executeQuery<PtrWaybillVoucherDO>(sql, LoadUnloadRecordListMapper(), params);
}
