#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "BaseDAO.h"
#include <string>

// 公告浏览记录 DAO
// t_notice_view_record 真实主键是 (notice_id, employee_id)，SQL 中显式按两列定位。
class NoticeViewRecordDAO : public BaseDAO
{
public:
    bool exists(int noticeId, int employeeId);
    int insert(int noticeId, int employeeId, const std::string& ip, const std::string& userAgent);
    int update(int noticeId, int employeeId, const std::string& ip, const std::string& userAgent);
    int incrementNoticePv(int64_t noticeId);
    int incrementNoticeUv(int64_t noticeId);
};