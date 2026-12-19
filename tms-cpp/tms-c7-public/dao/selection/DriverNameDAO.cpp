/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/12/01 21:25:00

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
#include "DriverNameDAO.h"
#include "Mapper.h"
#include "SelectionDaoUtil.h"

#include <limits>
#include <sstream>

namespace {

constexpr int DRIVER_STATUS_ACTIVE = 1;
constexpr int DRIVER_AUDIT_APPROVED = 2;

class DriverNameMapper : public Mapper<DriverNameRow>
{
public:
	DriverNameRow mapper(ResultSet* resultSet) const override
	{
		DriverNameRow row;
		row.driverId = static_cast<std::uint64_t>(resultSet->getUInt64("driver_id"));
		if (!resultSet->isNull("driver_name")) {
			row.driverName = resultSet->getString("driver_name").asStdString();
		}
		if (!resultSet->isNull("telephone")) {
			row.telephone = resultSet->getString("telephone").asStdString();
		}
		return row;
	}
};

} // namespace

std::string DriverNameDAO::buildNameListCondition(
	std::uint64_t enterpriseId, const std::string& driverName, const std::string& telephone, SqlParams& params) const
{
	std::ostringstream where;
	where << " WHERE enterprise_id = ? AND deleted_flag = 0 AND status = ? AND audit_status = ?";
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, enterpriseId);
	SQLPARAMS_PUSH(params, "i", std::int32_t, DRIVER_STATUS_ACTIVE);
	SQLPARAMS_PUSH(params, "i", std::int32_t, DRIVER_AUDIT_APPROVED);

	if (!driverName.empty()) {
		const std::string pattern = "%" + selection_dao_util::escapeLikePattern(driverName) + "%";
		where << " AND driver_name LIKE ? ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	if (!telephone.empty()) {
		const std::string pattern = "%" + selection_dao_util::escapeLikePattern(telephone) + "%";
		where << " AND telephone LIKE ? ESCAPE '!'";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	return where.str();
}

std::uint64_t DriverNameDAO::countNameList(std::uint64_t enterpriseId, const std::string& driverName, const std::string& telephone)
{
	if (enterpriseId == 0ULL) {
		return 0ULL;
	}
	SqlParams params;
	const std::string sql =
		"SELECT COUNT(driver_id) FROM t_driver" +
		buildNameListCondition(enterpriseId, driverName, telephone, params);
	return selection_dao_util::executeQueryCount(sqlSession, sql, params);
}

std::list<DriverNameRow> DriverNameDAO::selectNameListWithPage(
	std::uint64_t enterpriseId, const std::string& driverName, const std::string& telephone,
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
		"SELECT driver_id, driver_name, telephone FROM t_driver" +
		buildNameListCondition(enterpriseId, driverName, telephone, params) +
		" ORDER BY driver_id ASC LIMIT ?, ?";
	SQLPARAMS_PUSH(params, "ll", std::int64_t, offset);
	SQLPARAMS_PUSH(params, "ll", std::int64_t, limit);

	return selection_dao_util::executeQueryList<DriverNameRow>(
		sqlSession, sql, DriverNameMapper(), params);
}
