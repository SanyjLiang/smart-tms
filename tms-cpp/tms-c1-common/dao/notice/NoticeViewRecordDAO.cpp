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
#include "NoticeViewRecordDAO.h"

bool NoticeViewRecordDAO::exists(int noticeId, int employeeId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int, noticeId);
    SQLPARAMS_PUSH(params, "i", int, employeeId);
    return sqlSession->executeQueryNumerical(
        "SELECT COUNT(*) FROM t_notice_view_record WHERE notice_id = ? AND employee_id = ?",
        params) > 0;
}

int NoticeViewRecordDAO::insert(int noticeId, int employeeId,
    const std::string& ip, const std::string& userAgent)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int, noticeId);
    SQLPARAMS_PUSH(params, "i", int, employeeId);
    SQLPARAMS_PUSH(params, "s", std::string, ip);
    SQLPARAMS_PUSH(params, "s", std::string, userAgent);
    SQLPARAMS_PUSH(params, "s", std::string, ip);
    SQLPARAMS_PUSH(params, "s", std::string, userAgent);
    return sqlSession->executeUpdate(
        "INSERT INTO t_notice_view_record"
        " (notice_id,employee_id,page_view_count,first_ip,first_user_agent,last_ip,last_user_agent,create_time,update_time)"
        " VALUES (?,?,1,?,?,?,?,NOW(),NOW())",
        params);
}

int NoticeViewRecordDAO::update(int noticeId, int employeeId,
    const std::string& ip, const std::string& userAgent)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, ip);
    SQLPARAMS_PUSH(params, "s", std::string, userAgent);
    SQLPARAMS_PUSH(params, "i", int, noticeId);
    SQLPARAMS_PUSH(params, "i", int, employeeId);
    return sqlSession->executeUpdate(
        "UPDATE t_notice_view_record SET page_view_count = page_view_count + 1,"
        " last_ip = ?,last_user_agent = ?,update_time = NOW()"
        " WHERE notice_id = ? AND employee_id = ?",
        params);
}

int NoticeViewRecordDAO::incrementNoticePv(int64_t noticeId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, noticeId);
    return sqlSession->executeUpdate(
        "UPDATE t_notice SET page_view_count = page_view_count + 1"
        " WHERE notice_id = ? AND deleted_flag = 0", params);
}

int NoticeViewRecordDAO::incrementNoticeUv(int64_t noticeId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, noticeId);
    return sqlSession->executeUpdate(
        "UPDATE t_notice SET user_view_count = user_view_count + 1"
        " WHERE notice_id = ? AND deleted_flag = 0", params);
}