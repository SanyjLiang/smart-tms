#include "stdafx.h"
#include "DriverBankDAO.h"
#include "DriverBankMapper.h"

std::list<PtrDriverBankDO> DriverBankDAO::selectByNameList(const DriverBankNameQuery::Wrapper& query)
{
	// 默认卡优先展示，只查询未删除记录
	string sql = "SELECT bank_id, bank_name FROM t_driver_bank WHERE driver_id = ? AND deleted_flag = 0 "
		"ORDER BY default_flag DESC, bank_id";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, query->driverId.getValue(0));
	return sqlSession->executeQuery<PtrDriverBankDO>(sql, DriverBankMapper(), params);
}
