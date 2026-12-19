#include "stdafx.h"
#include "dao/data_selection/DriverDAO.h"
#include "dao/data_selection/DriverMapper.h"

std::string
DriverDAO::escapeLikeKeyword(const std::string& keyword)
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
DriverDAO::buildCondition(
	const DriverNameQuery::Wrapper& query,
	int64_t enterpriseId,
	SqlParams& params)
{
	std::string condition = " WHERE enterprise_id = ? AND deleted_flag = 0";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	const std::string driverName = query->driverName.getValue("");
	if (!driverName.empty())
	{
		condition += " AND driver_name LIKE CONCAT('%',?,'%') ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, escapeLikeKeyword(driverName));
	}

	const std::string telephone = query->telephone.getValue("");
	if (!telephone.empty())
	{
		condition += " AND telephone LIKE CONCAT('%',?,'%') ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, escapeLikeKeyword(telephone));
	}
	return condition;
}

uint64_t
DriverDAO::count(
	const DriverNameQuery::Wrapper& query,
	int64_t enterpriseId)
{
	std::string sql = "SELECT COUNT(*) FROM t_driver";
	SqlParams params;
	sql += buildCondition(query, enterpriseId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrDriverDO>
DriverDAO::selectWithPage(
	const DriverNameQuery::Wrapper& query,
	int64_t enterpriseId,
	uint64_t offset,
	uint64_t limit)
{
	std::string sql = "SELECT driver_id, driver_name, telephone FROM t_driver";
	SqlParams params;
	sql += buildCondition(query, enterpriseId, params);
	sql += " ORDER BY driver_id ASC LIMIT ?,?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
	SQLPARAMS_PUSH(params, "ull", uint64_t, limit);
	return sqlSession->executeQuery<PtrDriverDO>(sql, DriverMapper(), params);
}
