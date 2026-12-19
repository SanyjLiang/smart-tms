#pragma once
#ifndef _CASH_EXPENSE_DAO_
#define _CASH_EXPENSE_DAO_

#include <optional>
#include "BaseDAO.h"
#include "domain/do/Plain/CarCostCashPayDO.h"

class CashExpenseDAO : public BaseDAO
{
public:
	
	int insertPay(const CarCostCashPayDO& pay);

	int updatePay(const CarCostCashPayDO& pay);

	PtrCarCostCashPayDO selectPayById(uint64_t cashPayId);

	PtrCarCostCashPayDO selectById(const std::string& id);

	std::optional<std::pair<uint64_t, std::string>> selectCategoryById(uint64_t categoryId, int costType);
};

#endif // !_CASH_EXPENSE_DAO_
