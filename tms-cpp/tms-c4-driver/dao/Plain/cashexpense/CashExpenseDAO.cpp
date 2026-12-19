#include "stdafx.h"
#include "CashExpenseDAO.h"
#include "CashExpenseMapper.h"
#include <cerrno>
#include <cstdlib>

static bool parseId(const std::string& text, uint64_t& id)
{
	if (text.empty())
		return false;
	char* end = nullptr;
	errno = 0;
	const unsigned long long value = std::strtoull(text.c_str(), &end, 10);
	if (errno != 0 || end == text.c_str() || *end != '\0' || value == 0)
		return false;
	id = static_cast<uint64_t>(value);
	return true;
}

int CashExpenseDAO::insertPay(const CarCostCashPayDO& pay)
{
	return insert(pay);
}

int CashExpenseDAO::updatePay(const CarCostCashPayDO& pay)
{
	return update(pay);
}

PtrCarCostCashPayDO CashExpenseDAO::selectPayById(uint64_t cashPayId)
{
	const char* sql =
		"SELECT cash_pay_id, enterprise_id, waybill_id, driver_id, vehicle_id, category_id, "
		"cost_type, category_name, pay_mode, amount, attachment, remark, "
		"audit_status, audit_remark, create_user_id, create_user_name, create_user_type, "
		"create_user_type_desc, create_time, update_time "
		"FROM t_car_cost_cash_pay WHERE cash_pay_id = ?";
	return getSqlSession()->executeQueryOne<PtrCarCostCashPayDO>(sql, CashExpenseMapper(), "%ull", cashPayId);
}

PtrCarCostCashPayDO CashExpenseDAO::selectById(const std::string& id)
{
	uint64_t cashPayId = 0;
	if (!parseId(id, cashPayId))
		return nullptr;
	return selectPayById(cashPayId);
}

std::optional<std::pair<uint64_t, std::string>> CashExpenseDAO::selectCategoryById(uint64_t categoryId, int costType)
{
	// The category must belong to the cash cost type, otherwise an oil or ETC
	// category could be written into a cash pay record.
	const char* sql =
		"SELECT category_id, category_name FROM t_car_cost_category "
		"WHERE category_id = ? AND cost_type = ? AND deleted_flag = 0";
	auto category = getSqlSession()->executeQueryOne<std::pair<uint64_t, std::string>>(
		sql, CashCategoryMapper(), "%ull%i", categoryId, costType);
	if (category.first == 0)
		return std::nullopt;
	return category;
}
