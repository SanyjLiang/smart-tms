#include "stdafx.h"
#include "DriverBankCardListDAO.h"
#include "DriverBankCardListMapper.h"

std::list<DriverBankCardListDO>
DriverBankCardListDAO::selectByDriverId(const std::string& driverId)
{
	std::string sql =
		"SELECT b.bank_id, b.bank_account, d.driver_name "
		"FROM t_driver_bank b "
		"INNER JOIN t_driver d "
		"ON d.driver_id = b.driver_id "
		"WHERE b.deleted_flag = 0 "
		"AND d.deleted_flag = 0 "
		"AND d.status = 1 "
		"AND b.driver_id = ? ";

	SqlParams params;

	SQLPARAMS_PUSH(params, "s", std::string, driverId);

	sql += "ORDER BY b.default_flag DESC, b.create_time DESC";

	return sqlSession->executeQuery<DriverBankCardListDO>(
		sql,
		DriverBankCardListMapper(),
		params
	);
}
