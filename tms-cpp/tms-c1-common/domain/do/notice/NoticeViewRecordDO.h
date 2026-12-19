#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/24 17:55:00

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
#include "../DoInclude.h"

// 对应表：t_notice_view_record
// 真实主键是复合键 (notice_id, employee_id)，框架只支持单列主键，这里按 notice_id 注册
class NoticeViewRecordDO : public BaseDO {
    MYSQL_SYNTHESIZE(int, noticeId, NoticeId);
    MYSQL_SYNTHESIZE(int, employeeId, EmployeeId);
    MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
    MYSQL_SYNTHESIZE(string, firstIp, FirstIp);
    MYSQL_SYNTHESIZE(string, firstUserAgent, FirstUserAgent);
    MYSQL_SYNTHESIZE(string, lastIp, LastIp);
    MYSQL_SYNTHESIZE(string, lastUserAgent, LastUserAgent);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
    NoticeViewRecordDO() : BaseDO("t_notice_view_record") {
        MYSQL_ADD_FIELD_PK("notice_id", "i", noticeId);
        MYSQL_ADD_FIELD("employee_id", "i", employeeId);
        MYSQL_ADD_FIELD_NULLABLE("page_view_count", "i", pageViewCount, true);
        MYSQL_ADD_FIELD_NULLABLE("first_ip", "s", firstIp, true);
        MYSQL_ADD_FIELD_NULLABLE("first_user_agent", "s", firstUserAgent, true);
        MYSQL_ADD_FIELD_NULLABLE("last_ip", "s", lastIp, true);
        MYSQL_ADD_FIELD_NULLABLE("last_user_agent", "s", lastUserAgent, true);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
    }
};

typedef std::shared_ptr<NoticeViewRecordDO> PtrNoticeViewRecordDO;
