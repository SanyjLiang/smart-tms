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
#ifndef _NOTICEVISIBLERANGEDO_H_
#define _NOTICEVISIBLERANGEDO_H_
#include "./DoInclude.h"

#include <cstdint>
/**
 * Notice visible range entity, maps table t_notice_visible_range
 *
 * NOTE: the table has NO primary key, only a UNIQUE KEY
 * uk_notice_data (notice_id, data_type, data_id). BaseDO expects exactly one
 * primary field, so notice_id is registered as the primary field only to
 * satisfy the framework. The generic BaseDAO update / remove helpers must NOT
 * be used here: they build "WHERE notice_id = ?" and would touch every range
 * row of that notice. Always address a row by the full unique key:
 *     WHERE notice_id = ? AND data_type = ? AND data_id = ?
 */
class NoticeVisibleRangeDO : public BaseDO
{
	// Notice ID
	MYSQL_SYNTHESIZE(uint64_t, noticeId, NoticeId);
	// Data type: 1 employee, 2 department
	MYSQL_SYNTHESIZE(int, dataType, DataType);
	// Employee ID or department ID, depends on data_type
	MYSQL_SYNTHESIZE(uint64_t, dataId, DataId);
	// Create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
public:
	NoticeVisibleRangeDO() : BaseDO("t_notice_visible_range")
	{
		MYSQL_ADD_FIELD_PK("notice_id", "ull", noticeId);
		MYSQL_ADD_FIELD("data_type", "i", dataType);
		MYSQL_ADD_FIELD("data_id", "ull", dataId);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<NoticeVisibleRangeDO> PtrNoticeVisibleRangeDO;

#endif // !_NOTICEVISIBLERANGEDO_H_