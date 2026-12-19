#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/23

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
#ifndef _NOTICEVIEWRECORDDO_H_
#define _NOTICEVIEWRECORDDO_H_
#include "./DoInclude.h"

#include <cstdint>
/**
 * Notice view record entity, maps table t_notice_view_record
 *
 * NOTE: the real primary key of the table is COMPOSITE (notice_id, employee_id),
 * while BaseDAO supports only one primary field. Here notice_id is registered
 * as the primary field, so the generic update / remove helpers of BaseDAO must
 * NOT be used on this entity: they build "WHERE notice_id = ?" and would touch
 * every employee row of that notice. Always write explicit SQL instead:
 *     WHERE notice_id = ? AND employee_id = ?
 */
class NoticeViewRecordDO : public BaseDO
{
	// Notice ID, part of the composite primary key
	MYSQL_SYNTHESIZE(uint64_t, noticeId, NoticeId);
	// Employee ID, part of the composite primary key
	MYSQL_SYNTHESIZE(uint64_t, employeeId, EmployeeId);
	// View count of this employee on this notice
	MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
	// IP of the first view
	MYSQL_SYNTHESIZE(std::string, firstIp, FirstIp);
	// User agent of the first view
	MYSQL_SYNTHESIZE(std::string, firstUserAgent, FirstUserAgent);
	// IP of the latest view
	MYSQL_SYNTHESIZE(std::string, lastIp, LastIp);
	// User agent of the latest view
	MYSQL_SYNTHESIZE(std::string, lastUserAgent, LastUserAgent);
	// Create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
public:
	NoticeViewRecordDO() : BaseDO("t_notice_view_record")
	{
		MYSQL_ADD_FIELD_PK("notice_id", "ull", noticeId);
		MYSQL_ADD_FIELD("employee_id", "ull", employeeId);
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

#endif // !_NOTICEVIEWRECORDDO_H_