/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/29 10:00:00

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

namespace
{
	// Columns of one notice list row, in the order expected by NoticeMapper.
	constexpr char SUMMARY_COLUMNS[] = "n.notice_id, n.notice_type_id, n.title, n.publish_time, n.author";
}

/*
 * Same visibility rule as the C8 deployment: enterprise, push type that matches the
 * reader, not deleted, already published; a platform user also needs the notice to be
 * visible for everybody or for his employee/department, and to be an active employee;
 * a driver only sees notices flagged as visible for everybody.
 */
std::string NoticeDAO::buildCondition(const GetNoticeListQuery::Wrapper& query, const PayloadDTO& payload,
	std::uint64_t employeeId, SqlParams& params)
{
	std::string condition =
		" WHERE n.enterprise_id = ? AND n.notice_push_type = ?"
		" AND n.deleted_flag = 0 AND n.publish_time <= CURRENT_TIMESTAMP";
	SQLPARAMS_PUSH(params, "ll", int64_t, static_cast<int64_t>(payload.getEnterpriseId()));
	SQLPARAMS_PUSH(params, "i", int32_t, payload.getUserType());
	if (payload.getUserType() == 2)
	{
		condition += " AND n.all_visible_flag = 1";
	}
	else
	{
		condition +=
			" AND EXISTS (SELECT 1 FROM t_employee e"
			" WHERE e.employee_id = ? AND e.enterprise_id = n.enterprise_id"
			" AND e.deleted_flag = 0 AND e.disabled_flag = 0 AND e.leave_flag = 0"
			" AND (n.all_visible_flag = 1 OR EXISTS ("
			" SELECT 1 FROM t_notice_visible_range v WHERE v.notice_id = n.notice_id"
			" AND ((v.data_type = 1 AND v.data_id = e.employee_id)"
			" OR (v.data_type = 2 AND v.data_id = e.department_id)))))";
		SQLPARAMS_PUSH(params, "ull", uint64_t, employeeId);
	}

	const auto title = query->title ? query->title.getValue("") : std::string();
	if (!title.empty())
	{
		condition += " AND LOCATE(?, n.title) > 0";
		SQLPARAMS_PUSH(params, "s", std::string, title);
	}
	const std::uint64_t noticeTypeId = query->noticeTypeId ? static_cast<std::uint64_t>(query->noticeTypeId.getValue(0)) : 0;
	if (noticeTypeId > 0)
	{
		condition += " AND n.notice_type_id = ?";
		SQLPARAMS_PUSH(params, "ull", uint64_t, noticeTypeId);
	}
	return condition;
}

std::uint64_t NoticeDAO::count(const GetNoticeListQuery::Wrapper& query, const PayloadDTO& payload,
	std::uint64_t employeeId)
{
	SqlParams params;
	const auto condition = buildCondition(query, payload, employeeId, params);
	return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_notice n" + condition, params);
}

std::list<t_noticeDO> NoticeDAO::selectWithPage(const GetNoticeListQuery::Wrapper& query,
	const PayloadDTO& payload, std::uint64_t employeeId, std::uint64_t pageSize, std::uint64_t offset)
{
	SqlParams params;
	const auto condition = buildCondition(query, payload, employeeId, params);
	SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
	SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
	return sqlSession->executeQuery<t_noticeDO>(
		std::string("SELECT ") + SUMMARY_COLUMNS + " FROM t_notice n" + condition +
		" ORDER BY n.publish_time DESC, n.notice_id DESC LIMIT ? OFFSET ?",
		NoticeMapper(), params);
}
