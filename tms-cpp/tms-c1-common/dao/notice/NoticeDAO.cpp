/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "stdafx.h"
#include "NoticeDAO.h"
#include "NoticeDetailMapper.h"

std::string NoticeDAO::queryConditionBuilder(const NoticeQuery::Wrapper& query,
    const std::string& enterpriseId, int employeeId, SqlParams& params)
{
    stringstream sql;
    sql << " WHERE n.deleted_flag = 0";
    sql << " AND n.enterprise_id = ?";
    SQLPARAMS_PUSH(params, "s", std::string, enterpriseId);
    sql << " AND n.publish_time <= CURRENT_TIMESTAMP";

    // c8: title is fuzzy via LOCATE, keyword/publishTime range/onlyUnread are gone.
    if (query->title && !query->title->empty()) {
        sql << " AND LOCATE(?, n.title) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, query->title.getValue(""));
    }

    // c8 comment: 1 = notice, 2 = news/dynamic. 0 means no filter.
    uint64_t noticeTypeId = query->noticeTypeId ? query->noticeTypeId.getValue(0) : 0;
    if (noticeTypeId > 0) {
        sql << " AND n.notice_type_id = ?";
        SQLPARAMS_PUSH(params, "ull", uint64_t, noticeTypeId);
    }

    // c8: noticePushType is mandatory (1 platform side, 2 driver side); the
    // service also checks that it equals the token user type.
    int32_t noticePushType = query->noticePushType ? query->noticePushType.getValue(0) : 0;
    if (noticePushType > 0) {
        sql << " AND n.notice_push_type = ?";
        SQLPARAMS_PUSH(params, "i", int, static_cast<int>(noticePushType));
    }

    // c8 visibility: drivers only see all-visible notices, platform readers must
    // be an active employee matched by employee-id or department range.
    if (noticePushType == 2) {
        sql << " AND n.all_visible_flag = 1";
    }
    else {
        sql << " AND EXISTS (SELECT 1 FROM t_employee e"
               " WHERE e.employee_id = ? AND e.enterprise_id = n.enterprise_id"
               " AND e.deleted_flag = 0 AND e.disabled_flag = 0 AND e.leave_flag = 0"
               " AND (n.all_visible_flag = 1 OR EXISTS ("
               " SELECT 1 FROM t_notice_visible_range vr WHERE vr.notice_id = n.notice_id"
               " AND ((vr.data_type = 1 AND vr.data_id = e.employee_id)"
               " OR (vr.data_type = 2 AND vr.data_id = e.department_id)))))";
        SQLPARAMS_PUSH(params, "i", int, employeeId);
    }

    return sql.str();
}

uint64_t NoticeDAO::count(const NoticeQuery::Wrapper& query,
    const std::string& enterpriseId, int employeeId)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_notice n ";
    sql += queryConditionBuilder(query, enterpriseId, employeeId, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<NoticeListRow> NoticeDAO::selectWithPage(const NoticeQuery::Wrapper& query,
    const std::string& enterpriseId, int employeeId,
    uint64_t offset, uint64_t limit)
{
    SqlParams params;
    std::string sql =
        "SELECT n.notice_id,n.title,n.notice_type_id,"
        "DATE_FORMAT(n.publish_time,'%Y-%m-%d %H:%i:%s'),COALESCE(n.author,'')"
        " FROM t_notice n";
    sql += queryConditionBuilder(query, enterpriseId, employeeId, params);
    sql += " ORDER BY n.publish_time DESC, n.notice_id DESC";
    sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(limit);
    return sqlSession->executeQuery<NoticeListRow>(sql, NoticeMapper(), params);
}

NoticeDO NoticeDAO::queryById(uint64_t noticeId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, noticeId);
    std::string sql =
        "SELECT notice_id,title,notice_type_id,"
        "DATE_FORMAT(publish_time,'%Y-%m-%d %H:%i:%s'),"
        "COALESCE(author,''),content_text,COALESCE(attachment,'')"
        " FROM t_notice WHERE notice_id = ? AND deleted_flag = 0 LIMIT 1";
    return sqlSession->executeQueryOne<NoticeDO>(sql, NoticeDetailMapper(), params);
}
