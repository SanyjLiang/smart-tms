#include "stdafx.h"
#include "DataSelectDAO.h"
#include "ShipperNameMapper.h"

uint64_t DataSelectDAO::CountEnterprise(long long enterpriseId)
{
	string sql = "SELECT COUNT(*) FROM t_oa_enterprise WHERE enterprise_id = ? AND deleted_flag = 0";

	SqlParams params;
	params.push_back(SqlParam("ll", std::make_shared<int64_t>(enterpriseId)));

	return sqlSession->executeQueryNumerical(sql, params);
}

uint64_t DataSelectDAO::CountShipperName(long long enterpriseId, const string& keywords)
{
	string sql = "SELECT COUNT(*) FROM t_shipper s WHERE s.enterprise_id = ? AND s.deleted_flag = 0 AND s.disable_flag = 0";

	SqlParams params;
	params.push_back(SqlParam("ll", std::make_shared<int64_t>(enterpriseId)));
	if (!keywords.empty())
	{
		sql += " AND s.short_name LIKE ?";
		params.push_back(SqlParam("s", std::make_shared<string>("%" + keywords + "%")));
	}

	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<ShipperNameDO> DataSelectDAO::GetShipperNamePage(long long enterpriseId,
														   const string& keywords,
														   uint64_t offset,
														   uint64_t pageSize)
{
	// The full name lives in t_oa_enterprise, t_shipper only keeps the short name
	string sql =
		"SELECT s.shipper_id, s.short_name, e.enterprise_name "
		"FROM t_shipper s "
		"LEFT JOIN t_oa_enterprise e ON e.enterprise_id = s.enterprise_id "
		"WHERE s.enterprise_id = ? AND s.deleted_flag = 0 AND s.disable_flag = 0";

	SqlParams params;
	params.push_back(SqlParam("ll", std::make_shared<int64_t>(enterpriseId)));
	if (!keywords.empty())
	{
		sql += " AND s.short_name LIKE ?";
		params.push_back(SqlParam("s", std::make_shared<string>("%" + keywords + "%")));
	}
	sql += " ORDER BY s.shipper_id LIMIT ?, ?";
	params.push_back(SqlParam("ull", std::make_shared<uint64_t>(offset)));
	params.push_back(SqlParam("ull", std::make_shared<uint64_t>(pageSize)));

	return sqlSession->executeQuery<ShipperNameDO>(sql, ShipperNameMapper(), params);
}