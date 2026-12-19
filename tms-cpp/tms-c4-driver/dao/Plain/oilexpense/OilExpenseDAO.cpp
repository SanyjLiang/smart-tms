#include "stdafx.h"
#include "OilExpenseDAO.h"
#include "OilExpenseMapper.h"

int OilExpenseDAO::insertPay(const CarCostOilPayDO& pay)
{
	return insert(pay);
}

int OilExpenseDAO::updatePay(const CarCostOilPayDO& pay)
{
	return update(pay);
}

PtrCarCostOilPayDO OilExpenseDAO::selectPayById(uint64_t oilPayId)
{
	// Columns are listed explicitly, no SELECT * is used.
	const char* sql =
		"SELECT oil_pay_id, enterprise_id, waybill_id, driver_id, vehicle_id, oil_card_id, "
		"fuel_type, category_id, cost_type, category_name, pay_mode, amount, oil_consumption, "
		"attachment, remark, audit_status, audit_remark, create_user_id, create_user_name, "
		"create_user_type, create_user_type_desc, create_time, update_time "
		"FROM t_car_cost_oil_pay WHERE oil_pay_id = ?";
	return getSqlSession()->executeQueryOne<PtrCarCostOilPayDO>(sql, OilExpenseMapper(), "%ull", oilPayId);
}

std::optional<std::pair<uint64_t, std::string>> OilExpenseDAO::selectCategory(uint64_t costType, int payMode)
{
	const char* sql =
		"SELECT category_id, category_name FROM t_car_cost_category "
		"WHERE cost_type = ? AND pay_mode = ? AND deleted_flag = 0 "
		"ORDER BY sort LIMIT 1";
	auto category = getSqlSession()->executeQueryOne<std::pair<uint64_t, std::string>>(
		sql, OilCategoryMapper(), "%ull%i", costType, payMode);
	if (category.first == 0)
		return std::nullopt;
	return category;
}
