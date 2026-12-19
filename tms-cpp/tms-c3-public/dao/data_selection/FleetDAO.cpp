#include "stdafx.h"
#include <string>
#include "FleetDAO.h"
#include "FleetMapper.h"

std::string FleetDAO::escapeLikeKeyword(const std::string& keyword)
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

std::string FleetDAO::buildCondition(const FleetNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
{
	std::string condition = " WHERE enterprise_id = ? AND audit_status = 2 AND deleted_flag = 0";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	const std::string fleetName = query->fleetName.getValue("");
	if (!fleetName.empty())
	{
		const std::string pattern = escapeLikeKeyword(fleetName);
		condition += " AND (fleet_name LIKE CONCAT('%',?,'%') ESCAPE '!'";
		condition += " OR captain_name LIKE CONCAT('%',?,'%') ESCAPE '!')";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	return condition;
}

uint64_t FleetDAO::count(const FleetNameQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	std::string sql = "SELECT COUNT(*) FROM t_fleet";
	sql += buildCondition(query, enterpriseId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrFleetDO> FleetDAO::selectWithPage(
	const FleetNameQuery::Wrapper& query,
	int64_t enterpriseId,
	uint64_t offset,
	uint64_t limit)
{
	SqlParams params;
	std::string sql = "SELECT fleet_id, fleet_name, captain_name FROM t_fleet";
	sql += buildCondition(query, enterpriseId, params);
	sql += " ORDER BY fleet_id ASC LIMIT ?,?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
	SQLPARAMS_PUSH(params, "ull", uint64_t, limit);
	return sqlSession->executeQuery<PtrFleetDO>(sql, FleetMapper(), params);
}
