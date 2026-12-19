#include "stdafx.h"
#include "dao/data_selection/CarCostCategoryDAO.h"
#include "dao/data_selection/CarCostCategoryMapper.h"

std::string
CarCostCategoryDAO::escapeLikeKeyword(const std::string& keyword)
{
	// '!' is declared as the LIKE escape character in the generated SQL.
	std::string escaped;
	escaped.reserve(keyword.size() * 2);
	for (char one : keyword)
	{
		if (one == '%' || one == '_' || one == '!') escaped.push_back('!');
		escaped.push_back(one);
	}
	return escaped;
}

std::string
CarCostCategoryDAO::buildCondition(
	const InTransitCostCategoryQuery::Wrapper& query,
	SqlParams& params)
{
	std::string condition = " WHERE deleted_flag = 0";

	// costType is optional; absent means all cost types.
	if (query->costType)
	{
		condition += " AND cost_type = ?";
		SQLPARAMS_PUSH(params, "i", int32_t, query->costType.getValue(0));
	}

	if (query->payMode)
	{
		condition += " AND pay_mode = ?";
		SQLPARAMS_PUSH(params, "i", int32_t, query->payMode.getValue(0));
	}

	const std::string keywords = query->keywords.getValue("");
	if (!keywords.empty())
	{
		condition += " AND category_name LIKE CONCAT('%',?,'%') ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, escapeLikeKeyword(keywords));
	}
	return condition;
}

std::list<PtrCarCostCategoryDO>
CarCostCategoryDAO::selectByCondition(const InTransitCostCategoryQuery::Wrapper& query)
{
	std::string sql =
		"SELECT category_id, cost_type, category_name, pay_mode, sort, deleted_flag "
		"FROM t_car_cost_category";
	SqlParams params;
	sql += buildCondition(query, params);
	sql += " ORDER BY sort ASC, category_id ASC";
	return sqlSession->executeQuery<PtrCarCostCategoryDO>(sql, CarCostCategoryMapper(), params);
}
