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
#include "FeedbackDAO.h"
#include "FeedbackMapper.h"

#include <sstream>

namespace
{
    constexpr const char* FEEDBACK_COLUMNS =
        "f.feedback_id, f.feedback_content, f.feedback_attachment, "
        "f.create_user_id, f.create_user_name, f.department_id, "
        "f.create_user_type, f.create_user_type_desc, "
        "f.create_time, f.update_time, d.name AS department_name ";
}

std::string FeedbackDAO::buildQueryCondition(const FeedbackQuery::Wrapper& query, SqlParams& params) const
{
    std::ostringstream condition;
    condition << " WHERE 1=1";

    if (query->searchWord && !query->searchWord.getValue("").empty())
    {
        condition << " AND (f.feedback_content LIKE ? OR f.create_user_name LIKE ? OR d.name LIKE ?)";
        const std::string keyword = "%" + query->searchWord.getValue("") + "%";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }
    if (query->startDate && !query->startDate.getValue("").empty())
    {
        condition << " AND f.create_time >= ?";
        SQLPARAMS_PUSH(params, "dt", std::string, query->startDate.getValue(""));
    }
    if (query->endDate && !query->endDate.getValue("").empty())
    {
        condition << " AND f.create_time < DATE_ADD(?, INTERVAL 1 DAY)";
        SQLPARAMS_PUSH(params, "dt", std::string, query->endDate.getValue(""));
    }
    return condition.str();
}

uint64_t FeedbackDAO::count(const FeedbackQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql =
        "SELECT COUNT(*) FROM t_feedback f "
        "LEFT JOIN t_department d ON d.department_id = f.department_id";
    sql += buildQueryCondition(query, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrFeedbackDO> FeedbackDAO::selectWithPage(const FeedbackQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql =
        "SELECT " + std::string(FEEDBACK_COLUMNS) +
        "FROM t_feedback f "
        "LEFT JOIN t_department d ON d.department_id = f.department_id";
    sql += buildQueryCondition(query, params);
    sql += " ORDER BY f.create_time DESC, f.feedback_id DESC LIMIT ? OFFSET ?";

    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    return sqlSession->executeQuery<PtrFeedbackDO>(sql, FeedbackMapper(), params);
}

PtrFeedbackDO FeedbackDAO::selectById(uint64_t feedbackId)
{
    const std::string sql =
        "SELECT " + std::string(FEEDBACK_COLUMNS) +
        "FROM t_feedback f "
        "LEFT JOIN t_department d ON d.department_id = f.department_id "
        "WHERE f.feedback_id = ? LIMIT 1";
    return sqlSession->executeQueryOne<PtrFeedbackDO>(
        sql,
        FeedbackMapper(),
        "%ull",
        feedbackId);
}

uint64_t FeedbackDAO::selectDepartmentIdByUserId(uint64_t userId)
{
    return sqlSession->executeQueryNumerical(
        "SELECT department_id FROM t_employee WHERE employee_id = ? AND deleted_flag = 0 LIMIT 1",
        "%ull",
        userId);
}
