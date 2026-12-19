#include "stdafx.h"
#include "dao/data_selection/ShipperDAO.h"
#include "dao/data_selection/ShipperMapper.h"

std::string
ShipperDAO::escapeLikeKeyword(const std::string& keyword)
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
ShipperDAO::buildCondition(
	const ShipperNameQuery::Wrapper& query,
	int64_t enterpriseId,
	SqlParams& params)
{
	std::string condition = " WHERE enterprise_id = ? AND deleted_flag = 0";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	const std::string consignor = query->consignor.getValue("");
	if (!consignor.empty())
	{
		condition += " AND consignor LIKE CONCAT('%',?,'%') ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, escapeLikeKeyword(consignor));
	}
	return condition;
}

uint64_t
ShipperDAO::count(
	const ShipperNameQuery::Wrapper& query,
	int64_t enterpriseId)
{
	std::string sql = "SELECT COUNT(*) FROM t_shipper";
	SqlParams params;
	sql += buildCondition(query, enterpriseId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}


std::list<PtrShipperDO>
ShipperDAO::selectWithPage(
	const ShipperNameQuery::Wrapper& query,
	int64_t enterpriseId,
	uint64_t offset,
	uint64_t limit)
{
	std::string sql = "SELECT shipper_id, consignor FROM t_shipper";
	SqlParams params;
	sql += buildCondition(query, enterpriseId, params);
	sql += " ORDER BY shipper_id ASC LIMIT ?,?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
	SQLPARAMS_PUSH(params, "ull", uint64_t, limit);
	return sqlSession->executeQuery<PtrShipperDO>(sql, ShipperMapper(), params);
}