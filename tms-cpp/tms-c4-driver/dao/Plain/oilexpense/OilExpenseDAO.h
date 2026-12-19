#pragma once
#ifndef _OIL_EXPENSE_DAO_
#define _OIL_EXPENSE_DAO_

#include <optional>
#include "BaseDAO.h"
#include "domain/do/Plain/CarCostOilPayDO.h"

class OilExpenseDAO : public BaseDAO
{
public:
	// Insert one oil expense record and return the affected rows.
	int insertPay(const CarCostOilPayDO& pay);

	// Update one oil expense record; only the non-null fields of the DO are written.
	int updatePay(const CarCostOilPayDO& pay);

	// Query one record by primary key, returns nullptr when the record does not exist.
	PtrCarCostOilPayDO selectPayById(uint64_t oilPayId);

	// Query the first cost category of the given cost type and pay mode.
	std::optional<std::pair<uint64_t, std::string>> selectCategory(uint64_t costType, int payMode);
};

#endif // !_OIL_EXPENSE_DAO_
