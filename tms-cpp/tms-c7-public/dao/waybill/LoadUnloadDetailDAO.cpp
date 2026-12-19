#include "stdafx.h"
#include "LoadUnloadDetailDAO.h"
#include "LoadUnloadDetailMapper.h"

PtrWaybillVoucherDO LoadUnloadDetailDAO::selectByVoucherId(
	const LoadUnloadDetailQuery::Wrapper& query)
{
	string sql = "SELECT waybill_voucher_id, waybill_id, type, location, "
		"longitude, latitude, attachment, scene_attachment, pound_list_attachment, create_time "
		"FROM t_waybill_voucher WHERE waybill_voucher_id = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, query->voucherId.getValue(0));
	return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(sql, LoadUnloadDetailMapper(), params);
}
