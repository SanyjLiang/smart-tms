#pragma once

#include <string>
#include "BaseDAO.h"
#include "domain/do/CarCostCategoryDO.h"
#include "domain/query/data_selection/InTransitCostCategoryQuery.h"

// Data access object for the in-transit cost category selection.
class CarCostCategoryDAO : public BaseDAO
{
private:
	// Escape LIKE wildcards so that the keyword is matched as plain text.
	static std::string escapeLikeKeyword(const std::string& keyword);
	// Build the SQL condition string based on the query parameters.
	static std::string buildCondition(const InTransitCostCategoryQuery::Wrapper& query, SqlParams& params);
public:
	// Select the categories that match the condition, ordered by their sort number.
	std::list<PtrCarCostCategoryDO> selectByCondition(const InTransitCostCategoryQuery::Wrapper& query);
};
