/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 18:00:00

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
#include "NoticeDAO.h"
#include "NoticeMapper.h"

#include <charconv>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
    constexpr char SUMMARY_COLUMNS[] =
        "n.notice_id, n.notice_type_id, n.title, n.publish_time, n.author";

    sql::Connection& getConnection(SqlSession& session)
    {
        auto* connection = session.getConnection();
        if (!connection) {
            throw std::runtime_error("Database connection is unavailable");
        }
        return *connection;
    }

    std::unique_ptr<sql::PreparedStatement> prepare(
        sql::Connection& connection, const std::string& sql, const SqlParams& params)
    {
        std::unique_ptr<sql::PreparedStatement> statement(connection.prepareStatement(sql));
        SQL_ARG_EXEC_3(params, statement);
        return statement;
    }

    std::string buildVisibilityCondition(
        const PayloadDTO& payload, std::uint64_t employeeId, SqlParams& params)
    {
        std::string condition =
            " WHERE n.enterprise_id = ? AND n.notice_push_type = ?"
            " AND n.deleted_flag = 0 AND n.publish_time <= CURRENT_TIMESTAMP";
        SQLPARAMS_PUSH(params, "ll", int64_t, payload.getEnterpriseId());
        SQLPARAMS_PUSH(params, "i", int32_t, payload.getUserType());

        if (payload.getUserType() == 2) {
            return condition + " AND n.all_visible_flag = 1";
        }

        condition +=
            " AND EXISTS (SELECT 1 FROM t_employee e"
            " WHERE e.employee_id = ? AND e.enterprise_id = n.enterprise_id"
            " AND e.deleted_flag = 0 AND e.disabled_flag = 0 AND e.leave_flag = 0"
            " AND (n.all_visible_flag = 1 OR EXISTS ("
            " SELECT 1 FROM t_notice_visible_range v WHERE v.notice_id = n.notice_id"
            " AND ((v.data_type = 1 AND v.data_id = e.employee_id)"
            " OR (v.data_type = 2 AND v.data_id = e.department_id)))))";
        SQLPARAMS_PUSH(params, "ull", uint64_t, employeeId);
        return condition;
    }

    PtrNoticeDO selectOne(sql::Connection& connection, const std::string& sql, const SqlParams& params)
    {
        auto statement = prepare(connection, sql, params);
        std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
        return rows->next() ? NoticeMapper(true).mapper(rows.get()) : PtrNoticeDO{};
    }
}

std::string NoticeDAO::queryConditionBuilder(const NoticeQuery::Wrapper& query,
    const PayloadDTO& payload, std::uint64_t employeeId, SqlParams& params)
{
    auto condition = buildVisibilityCondition(payload, employeeId, params);
    const auto title = query->title.getValue("");
    if (!title.empty()) {
        condition += " AND LOCATE(?, n.title) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, title);
    }
    const uint64_t noticeTypeId = query->noticeTypeId.getValue(0);
    if (noticeTypeId > 0) {
        condition += " AND n.notice_type_id = ?";
        SQLPARAMS_PUSH(params, "ull", uint64_t, noticeTypeId);
    }

    return condition;
}

std::uint64_t NoticeDAO::count(const NoticeQuery::Wrapper& query, const PayloadDTO& payload,
    std::uint64_t employeeId)
{
    SqlParams params;
    const auto condition = queryConditionBuilder(query, payload, employeeId, params);
    auto statement = prepare(getConnection(*sqlSession), "SELECT COUNT(*) FROM t_notice n" + condition,
        params);
    std::unique_ptr<sql::ResultSet> row(statement->executeQuery());
    if (!row->next()) {
        throw std::runtime_error("Notice count query returned no result");
    }
    return row->getUInt64(1);
}

std::list<PtrNoticeDO> NoticeDAO::selectWithPage(const NoticeQuery::Wrapper& query,
    const PayloadDTO& payload, std::uint64_t employeeId, std::uint64_t pageSize, std::uint64_t offset)
{
    SqlParams params;
    const auto condition = queryConditionBuilder(query, payload, employeeId, params);
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    auto select = prepare(getConnection(*sqlSession), std::string("SELECT ") + SUMMARY_COLUMNS +
        " FROM t_notice n" + condition + " ORDER BY n.publish_time DESC, n.notice_id DESC LIMIT ? OFFSET ?",
        params);
    std::unique_ptr<sql::ResultSet> rows(select->executeQuery());
    const NoticeMapper mapper;
    std::list<PtrNoticeDO> notices;
    while (rows->next()) {
        notices.push_back(mapper.mapper(rows.get()));
    }
    return notices;
}

PtrNoticeDO NoticeDAO::selectById(std::uint64_t noticeId, const PayloadDTO& payload,
    std::uint64_t employeeId, bool lockForUpdate)
{
    SqlParams params;
    const auto condition = buildVisibilityCondition(payload, employeeId, params);
    SQLPARAMS_PUSH(params, "ull", uint64_t, noticeId);
    auto sql = std::string("SELECT ") + SUMMARY_COLUMNS +
        ", n.content_text, n.attachment FROM t_notice n" + condition + " AND n.notice_id = ?";
    if (lockForUpdate) {
        sql += " FOR UPDATE";
    }
    return selectOne(getConnection(*sqlSession), sql, params);
}

bool NoticeDAO::hasEmployeeView(std::uint64_t noticeId, std::uint64_t employeeId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, noticeId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, employeeId);
    auto statement = prepare(getConnection(*sqlSession),
        "SELECT 1 FROM t_notice_view_record WHERE notice_id = ? AND employee_id = ? FOR UPDATE",
        params);
    std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    return rows->next();
}
