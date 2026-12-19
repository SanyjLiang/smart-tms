/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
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
#include "SqlTransaction.h"
#include <cstddef>
#include <string>

namespace
{
PtrNoticeDO mapNotice(ResultSet& row)
{
    auto notice = std::make_shared<t_noticeDO>();
    notice->setNoticeId(row.getString("notice_id").asStdString());
    notice->setNoticeTypeId(row.getString("notice_type_id").asStdString());
    notice->setTitle(row.getString("title").asStdString());
    notice->setPublishTime(row.getString("publish_time").asStdString());
    notice->setContentText(row.getString("content_text").asStdString());
    notice->setContentHtml(row.getString("content_html").asStdString());
    if (!row.isNull("author")) notice->setAuthor(row.getString("author").asStdString());
    if (!row.isNull("attachment")) notice->setAttachment(row.getString("attachment").asStdString());
    return notice;
}

// Keep a header value inside the column length so an over long value can not fail the write.
std::string truncate(const std::string& value, std::size_t limit)
{
    return value.size() > limit ? value.substr(0, limit) : value;
}
}

PtrNoticeDO D1NoticeDAO::queryAndRecordView(uint64_t noticeId, uint64_t enterpriseId,
                                            NoticeAudience audience, uint64_t userId,
                                            const std::string& ip, const std::string& userAgent)
{
    SqlTransaction db;
    const bool isDriver = audience == NoticeAudience::Driver;
    std::string sql = "SELECT n.notice_id, n.notice_type_id, n.title, n.publish_time, n.author, "
                      "n.content_text, n.content_html, n.attachment FROM t_notice n ";
    if (isDriver) {
        sql += "JOIN t_driver actor ON actor.driver_id = ? AND actor.enterprise_id = n.enterprise_id "
               "AND actor.status = 1 AND actor.deleted_flag = 0 ";
    } else {
        sql += "JOIN t_employee actor ON actor.employee_id = ? AND actor.enterprise_id = n.enterprise_id "
               "AND actor.disabled_flag = 0 AND actor.deleted_flag = 0 AND actor.leave_flag = 0 ";
    }
    sql += "WHERE n.notice_id = ? AND n.enterprise_id = ? AND n.notice_push_type = ? "
           "AND n.deleted_flag = 0 AND n.publish_time <= CURRENT_TIMESTAMP ";
    if (isDriver) {
        // The schema defines range entries for employees and departments.
        sql += "AND n.all_visible_flag = 1 ";
    } else {
        sql += "AND (n.all_visible_flag = 1 OR EXISTS ("
               "SELECT r.data_id FROM t_notice_visible_range r WHERE r.notice_id = n.notice_id "
               "AND ((r.data_type = 1 AND r.data_id = actor.employee_id) "
               "OR (r.data_type = 2 AND r.data_id = actor.department_id)))) ";
    }
    sql += "FOR UPDATE";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, userId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, noticeId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "i", int32_t, static_cast<int32_t>(audience));
    auto notice = db.queryOne(sql, params, mapNotice);
    if (!notice) return nullptr;

    // Access information of the reader: first and last IP, first and last user agent.
    const std::string safeIp = truncate(ip.empty() ? std::string("unknown") : ip, 255);
    const std::string safeAgent = truncate(userAgent, 1000);
    // The reference driver module stores a driver ID in this existing viewer key.
    SqlParams view;
    SQLPARAMS_PUSH(view, "ull", uint64_t, noticeId);
    SQLPARAMS_PUSH(view, "ull", uint64_t, userId);
    const bool firstView = !db.exists(
        "SELECT employee_id FROM t_notice_view_record WHERE notice_id = ? AND employee_id = ? FOR UPDATE", view);
    if (firstView) {
        SqlParams insert;
        SQLPARAMS_PUSH(insert, "ull", uint64_t, noticeId);
        SQLPARAMS_PUSH(insert, "ull", uint64_t, userId);
        SQLPARAMS_PUSH(insert, "s", std::string, safeIp);
        SQLPARAMS_PUSH(insert, "s", std::string, safeAgent);
        SQLPARAMS_PUSH(insert, "s", std::string, safeIp);
        SQLPARAMS_PUSH(insert, "s", std::string, safeAgent);
        db.execute("INSERT INTO t_notice_view_record"
                   " (notice_id, employee_id, page_view_count, first_ip, first_user_agent,"
                   " last_ip, last_user_agent, create_time, update_time)"
                   " VALUES (?, ?, 1, ?, ?, ?, ?, CURRENT_TIMESTAMP, CURRENT_TIMESTAMP)", insert);
    } else {
        SqlParams update;
        SQLPARAMS_PUSH(update, "s", std::string, safeIp);
        SQLPARAMS_PUSH(update, "s", std::string, safeAgent);
        SQLPARAMS_PUSH(update, "ull", uint64_t, noticeId);
        SQLPARAMS_PUSH(update, "ull", uint64_t, userId);
        db.execute("UPDATE t_notice_view_record SET page_view_count = COALESCE(page_view_count, 0) + 1,"
                   " last_ip = ?, last_user_agent = ?, update_time = CURRENT_TIMESTAMP"
                   " WHERE notice_id = ? AND employee_id = ?", update);
    }
    SqlParams counters;
    SQLPARAMS_PUSH(counters, "i", int32_t, firstView ? 1 : 0);
    SQLPARAMS_PUSH(counters, "ull", uint64_t, noticeId);
    db.execute("UPDATE t_notice SET page_view_count = page_view_count + 1, "
               "user_view_count = user_view_count + ? WHERE notice_id = ?", counters);
    db.commit();
    return notice;
}
