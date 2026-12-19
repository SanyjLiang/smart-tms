#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qiling
 @Date: 2026/11/21 16:30:00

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
#include <cstdint>
#include "../DoInclude.h"

/**
 * Notice view record, mapped to table t_notice_view_record.
 * The table has a composite primary key (notice_id, employee_id).
 */
class NoticeViewRecordDO : public BaseDO
{
	// Notice id, part of the composite primary key
	MYSQL_SYNTHESIZE(int64_t, noticeId, NoticeId);
	// Employee id, part of the composite primary key
	MYSQL_SYNTHESIZE(int64_t, employeeId, EmployeeId);
	// View count of this employee
	MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
	// First visit ip
	MYSQL_SYNTHESIZE(string, firstIp, FirstIp);
	// First visit user agent
	MYSQL_SYNTHESIZE(string, firstUserAgent, FirstUserAgent);
	// Last visit ip
	MYSQL_SYNTHESIZE(string, lastIp, LastIp);
	// Last visit user agent
	MYSQL_SYNTHESIZE(string, lastUserAgent, LastUserAgent);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	NoticeViewRecordDO() : BaseDO("t_notice_view_record")
	{
		MYSQL_ADD_FIELD_PK("notice_id", "ll", noticeId);
		MYSQL_ADD_FIELD("employee_id", "ll", employeeId);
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

// Note: BaseDAO::update only updates by a single primary key.
// For this composite key table, the service layer must use custom SQL
// with both notice_id and employee_id in the WHERE clause.

#endif // !_NOTICE_VIEW_RECORD_DO_H_