/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "ShipperDAO.h"
#include "ShipperMapper.h"
#include "SelectionDaoUtil.h"

#include <limits>
#include <sstream>

std::string ShipperDAO::buildNameListCondition(
	std::uint64_t enterpriseId, const std::string& keyword, SqlParams& params) const
{
	std::ostringstream where;
	where << " WHERE enterprise_id = ? AND deleted_flag = 0 AND disable_flag = 0";
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, enterpriseId);

	if (!keyword.empty()) {
		const std::string pattern = "%" + selection_dao_util::escapeLikePattern(keyword) + "%";
		where << " AND consignor LIKE ? ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	return where.str();
}

std::uint64_t ShipperDAO::countNameList(std::uint64_t enterpriseId, const std::string& keyword)
{
	if (enterpriseId == 0ULL) {
		return 0ULL;
	}
	SqlParams params;
	const std::string sql =
		"SELECT COUNT(shipper_id) FROM t_shipper" +
		buildNameListCondition(enterpriseId, keyword, params);
	return selection_dao_util::executeQueryCount(sqlSession, sql, params);
}

std::list<PtrShipperDO> ShipperDAO::selectNameListWithPage(
	std::uint64_t enterpriseId, const std::string& keyword,
	std::uint64_t pageIndex, std::uint64_t pageSize)
{
	if (enterpriseId == 0ULL || pageIndex == 0 || pageSize == 0) {
		return {};
	}
	constexpr std::uint64_t maxI64 = static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)());
	if (pageIndex - 1 > maxI64 / pageSize) {
		return {};
	}
	const std::int64_t offset = static_cast<std::int64_t>((pageIndex - 1) * pageSize);
	const std::int64_t limit = static_cast<std::int64_t>(pageSize > maxI64 ? maxI64 : pageSize);

	SqlParams params;
	const std::string sql =
		"SELECT shipper_id, consignor FROM t_shipper" +
		buildNameListCondition(enterpriseId, keyword, params) +
		" ORDER BY shipper_id ASC LIMIT ?, ?";
	SQLPARAMS_PUSH(params, "ll", std::int64_t, offset);
	SQLPARAMS_PUSH(params, "ll", std::int64_t, limit);

	return selection_dao_util::executeQueryList<PtrShipperDO>(
		sqlSession, sql, ShipperNameMapper(), params);
}
