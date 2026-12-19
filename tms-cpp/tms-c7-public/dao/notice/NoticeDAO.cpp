/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/28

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

#include <stdexcept>

namespace {

constexpr std::int32_t PLATFORM_PUSH_TYPE = 1;
constexpr std::int32_t DRIVER_PUSH_TYPE = 2;

// 可见范围只记录员工和部门。司机端读取本企业面向全员发布的司机公告。
// EXISTS 避免一条公告同时命中员工和部门范围时产生两条结果。
constexpr char VISIBLE_NOTICE_CONDITION[] = R"sql(
    FROM t_notice AS n
    WHERE n.enterprise_id = ?
      AND n.notice_push_type = ?
      AND n.deleted_flag = 0
      AND n.publish_time <= CURRENT_TIMESTAMP
      AND (
          n.all_visible_flag = 1
          OR (n.notice_push_type = 1 AND EXISTS (
              SELECT 1
              FROM t_employee AS e
              JOIN t_notice_visible_range AS r ON r.notice_id = n.notice_id
              WHERE e.employee_id = ?
                AND e.enterprise_id = n.enterprise_id
                AND e.deleted_flag = 0
                AND ((r.data_type = 1 AND r.data_id = e.employee_id)
                  OR (r.data_type = 2 AND r.data_id = e.department_id))
          ))
      )
)sql";

void appendOptionalFilters(std::string& sql, const std::string& title, std::uint64_t noticeTypeId)
{
    if (!title.empty())
    {
        sql += " AND LOCATE(?, n.title) > 0";
    }
    if (noticeTypeId > 0)
    {
        sql += " AND n.notice_type_id = ?";
    }
}

void bindOptionalFilters(sql::PreparedStatement& statement, int& index,
                         const std::string& title, std::uint64_t noticeTypeId)
{
    if (!title.empty())
    {
        statement.setString(index++, title);
    }
    if (noticeTypeId > 0)
    {
        statement.setUInt64(index++, noticeTypeId);
    }
}

bool isValidAudience(std::int64_t enterpriseId, std::int32_t noticePushType, std::int64_t employeeId)
{
    return enterpriseId > 0 && (noticePushType == DRIVER_PUSH_TYPE ||
        (noticePushType == PLATFORM_PUSH_TYPE && employeeId > 0));
}

std::unique_ptr<sql::PreparedStatement> prepareVisibleQuery(SqlSession& session, const std::string& query,
    std::int64_t enterpriseId, std::int32_t noticePushType, std::int64_t employeeId)
{
    auto* connection = session.getConnection();
    if (!connection)
    {
        throw std::runtime_error("Notice database connection is unavailable.");
    }
    // 显式使用数据库列的字符集，避免公告正文中的四字节字符丢失。
    std::unique_ptr<sql::Statement> charset(connection->createStatement());
    charset->execute("SET NAMES utf8mb4");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(query));
    statement->setInt64(1, enterpriseId);
    statement->setInt(2, noticePushType);
    statement->setInt64(3, employeeId);
    return statement;
}

}

std::uint64_t NoticeDAO::countVisibleList(std::int64_t enterpriseId, std::int32_t noticePushType,
                                            std::int64_t employeeId, const std::string& title,
                                            std::uint64_t noticeTypeId)
{
    if (!isValidAudience(enterpriseId, noticePushType, employeeId))
    {
        return 0ULL;
    }

    std::string query = std::string("SELECT COUNT(*)") + VISIBLE_NOTICE_CONDITION;
    appendOptionalFilters(query, title, noticeTypeId);
    const auto statement = prepareVisibleQuery(*sqlSession, query, enterpriseId, noticePushType, employeeId);
    int index = 4;
    bindOptionalFilters(*statement, index, title, noticeTypeId);
    const std::unique_ptr<sql::ResultSet> row(statement->executeQuery());
    return row->next() ? row->getUInt64(1) : 0ULL;
}

std::list<PtrNoticeDO> NoticeDAO::selectVisibleList(std::int64_t enterpriseId, std::int32_t noticePushType,
                                                   std::int64_t employeeId, const std::string& title,
                                                   std::uint64_t noticeTypeId, std::uint64_t pageSize,
                                                   std::uint64_t offset)
{
    std::list<PtrNoticeDO> notices;
    if (!isValidAudience(enterpriseId, noticePushType, employeeId) || pageSize == 0)
    {
        return notices;
    }

    // 列表返回摘要字段，按发布时间与编号倒序分页。
    std::string query = std::string("SELECT n.notice_id, n.notice_type_id, n.title, n.publish_time, n.author") +
        VISIBLE_NOTICE_CONDITION;
    appendOptionalFilters(query, title, noticeTypeId);
    query += " ORDER BY n.publish_time DESC, n.notice_id DESC LIMIT ? OFFSET ?";
    const auto statement = prepareVisibleQuery(*sqlSession, query, enterpriseId, noticePushType, employeeId);
    int index = 4;
    bindOptionalFilters(*statement, index, title, noticeTypeId);
    statement->setUInt64(index++, pageSize);
    statement->setUInt64(index++, offset);
    const std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    const NoticeMapper mapper(false);
    while (rows->next())
    {
        notices.push_back(mapper.mapper(rows.get()));
    }
    return notices;
}

PtrNoticeDO NoticeDAO::selectVisibleById(std::int64_t enterpriseId, std::int32_t noticePushType,
                                         std::int64_t employeeId, std::int64_t noticeId)
{
    if (!isValidAudience(enterpriseId, noticePushType, employeeId) || noticeId <= 0)
    {
        return nullptr;
    }

    const std::string query = std::string(
        "SELECT n.notice_id, n.notice_type_id, n.title, n.publish_time, n.author, n.content_text, n.attachment") +
        VISIBLE_NOTICE_CONDITION + " AND n.notice_id = ?";
    const auto statement = prepareVisibleQuery(*sqlSession, query, enterpriseId, noticePushType, employeeId);
    statement->setInt64(4, noticeId);
    const std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    return rows->next() ? NoticeMapper(true).mapper(rows.get()) : nullptr;
}
