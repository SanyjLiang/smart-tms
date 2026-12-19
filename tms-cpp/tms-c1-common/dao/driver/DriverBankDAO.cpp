#include "stdafx.h"
#include "DriverBankDAO.h"
#include "DriverBankMapper.h"

std::list<DriverBankDO> DriverBankDAO::selectByDriverId(int64_t driverId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, driverId);

	// 已删除的卡不要，默认卡排前面
	std::string sql =
		"SELECT b.bank_id, b.bank_name"
		" FROM t_driver_bank b"
		" WHERE b.driver_id = ? AND b.deleted_flag = 0"
		" ORDER BY b.default_flag DESC, b.bank_id DESC";
	return sqlSession->executeQuery<DriverBankDO>(sql, DriverBankMapper(), params);
}