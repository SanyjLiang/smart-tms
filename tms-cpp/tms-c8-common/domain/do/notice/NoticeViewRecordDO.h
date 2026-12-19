#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 15:00:00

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
#ifndef _NOTICE_VIEW_RECORD_DO_H_
#define _NOTICE_VIEW_RECORD_DO_H_

#include "../DoInclude.h"

class NoticeViewRecordDO : public BaseDO
{
    // Notice ID
    MYSQL_SYNTHESIZE(uint64_t, noticeId, NoticeId);
    // Employee ID
    MYSQL_SYNTHESIZE(uint64_t, employeeId, EmployeeId);
    // Number of views by this employee
    MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
    // IP address of the first view
    MYSQL_SYNTHESIZE(string, firstIp, FirstIp);
    // User agent of the first view
    MYSQL_SYNTHESIZE(string, firstUserAgent, FirstUserAgent);
    // IP address of the latest view
    MYSQL_SYNTHESIZE(string, lastIp, LastIp);
    // User agent of the latest view
    MYSQL_SYNTHESIZE(string, lastUserAgent, LastUserAgent);
    // Creation time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // Last update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    NoticeViewRecordDO() : BaseDO("t_notice_view_record")
    {
        // The DAO must use both notice_id and employee_id to identify a record.
        MYSQL_ADD_FIELD_NULLABLE("notice_id", "ull", noticeId, false);
        MYSQL_ADD_FIELD_NULLABLE("employee_id", "ull", employeeId, false);
        MYSQL_ADD_FIELD_NULLABLE("page_view_count", "i", pageViewCount, true);
        MYSQL_ADD_FIELD_NULLABLE("first_ip", "s", firstIp, true);
        MYSQL_ADD_FIELD_NULLABLE("first_user_agent", "s", firstUserAgent, true);
        MYSQL_ADD_FIELD_NULLABLE("last_ip", "s", lastIp, true);
        MYSQL_ADD_FIELD_NULLABLE("last_user_agent", "s", lastUserAgent, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
    }
};

typedef std::shared_ptr<NoticeViewRecordDO> PtrNoticeViewRecordDO;

#endif // !_NOTICE_VIEW_RECORD_DO_H_
