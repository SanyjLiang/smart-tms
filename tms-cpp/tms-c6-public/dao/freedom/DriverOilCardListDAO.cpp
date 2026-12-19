#include "stdafx.h"
#include "DriverOilCardListDAO.h"
#include "DriverOilCardListMapper.h"

std::list<DriverOilCardListDO> DriverOilCardListDAO::selectByDriverId(
	const std::string& driverId)
{
	// 只查询下拉框需要的字段，避免 SELECT *
	const std::string sql =
		"SELECT oil_card_id, oil_card_no, type, balance "
		"FROM t_oil_card "
		"WHERE use_driver_id = ? "
		"AND disabled_flag = 0 "
		"AND deleted_flag = 0 "
		"ORDER BY type ASC, oil_card_no ASC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, driverId);

	return sqlSession->executeQuery<DriverOilCardListDO>(
		sql,
		DriverOilCardListMapper(),
		params);
}
