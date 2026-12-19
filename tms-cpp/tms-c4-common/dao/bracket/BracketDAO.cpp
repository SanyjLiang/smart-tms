/*
 Copyright Zero One Star. All rights reserved.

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
#include "BracketDAO.h"
#include "BracketMapper.h"

#include <stdexcept>

std::string BracketDAO::queryConditionBuilder(const BracketQuery::Wrapper& query,
    std::int64_t userId, SqlParams& filters)
{
    std::string from = " FROM t_bracket AS src WHERE src.deleted_flag = 0";
    // A signed identity must resolve to one active account in one enterprise.
    from += " AND src.enterprise_id = ("
        "SELECT MIN(caller.enterprise_id) FROM ("
        "SELECT enterprise_id, deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0 AS active "
        "FROM t_employee WHERE employee_id = ? "
        "UNION ALL "
        "SELECT enterprise_id, deleted_flag = 0 AND status = 1 AS active "
        "FROM t_driver WHERE driver_id = ?"
        ") AS caller HAVING COUNT(*) = 1 AND MAX(caller.active) = 1 "
        "AND MIN(caller.enterprise_id) > 0)";
    SQLPARAMS_PUSH(filters, "ll", std::int64_t, userId);
    SQLPARAMS_PUSH(filters, "ll", std::int64_t, userId);

    from += " AND NOT EXISTS (SELECT 1 FROM t_vehicle v WHERE v.bracket_id = src.bracket_id"
        " AND v.enterprise_id = src.enterprise_id AND v.disabled_flag = 0 AND v.deleted_flag = 0 AND v.vehicle_id <> ?)";
    SQLPARAMS_PUSH(filters, "ull", std::uint64_t, query->vehicleId.getValue(0));

    if (query->bracketNo && !query->bracketNo->empty()) {
        from += " AND INSTR(src.bracket_no, ?) > 0";
        SQLPARAMS_PUSH(filters, "s", std::string, query->bracketNo.getValue({}));
    }
    return from;
}

BracketDAO::Page BracketDAO::selectWithPage(const BracketQuery::Wrapper& query, std::int64_t userId)
{
    SqlParams filters;
    const auto from = queryConditionBuilder(query, userId, filters);
    const std::string projection =
        "SELECT src.bracket_id AS item_id, src.create_time AS sort_time, "
        "src.bracket_no, src.type, src.owner, src.audit_status";
    constexpr auto resultColumns =
        "page_rows.item_id, page_rows.bracket_no, page_rows.type, page_rows.owner, page_rows.audit_status";

    // A single statement keeps the count and page in the same snapshot.
    const auto sql = std::string("SELECT totals.record_count, ") + resultColumns +
        " FROM (SELECT COUNT(*) AS record_count" + from + ") AS totals "
        "LEFT JOIN (" + projection + from +
        " ORDER BY sort_time DESC, item_id DESC LIMIT ?, ?) AS page_rows ON TRUE "
        "ORDER BY page_rows.sort_time DESC, page_rows.item_id DESC";

    const auto pageSize = query->pageSize.getValue(10);
    const auto offset = (query->pageIndex.getValue(1) - 1) * pageSize;
    SqlParams params = filters;
    params.insert(params.end(), filters.begin(), filters.end());
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, offset);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, pageSize);

    auto* connection = sqlSession->getConnection();
    if (!connection) {
        throw std::runtime_error("Could not acquire a database connection");
    }
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<sql::ResultSet> result(statement->executeQuery());

    Page page;
    const BracketMapper mapper;
    while (result->next()) {
        page.total = result->getUInt64("record_count");
        if (!result->isNull("item_id")) {
            page.rows.push_back(mapper.mapper(result.get()));
        }
    }
    return page;
}
