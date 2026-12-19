#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
 @Date: 2026/11/25 16:38:39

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
#ifndef _NOTICE_VISIBLE_RANGE_DO_H_
#define _NOTICE_VISIBLE_RANGE_DO_H_
#include <cstdint>
#include "../DoInclude.h"

/**
 * NoticeVisibleRange data object, mapped to table t_notice_visible_range.
 *
 * The table declares no primary key. The first column is used as the primary field
 * so that BaseDAO keep working; business code should not rely on it as a unique key.
 */
class NoticeVisibleRangeDO : public BaseDO
{
	// Primary key, Notice id
	MYSQL_SYNTHESIZE(int64_t, noticeId, NoticeId);
	// Data type
	MYSQL_SYNTHESIZE(int, dataType, DataType);
	// Data id
	MYSQL_SYNTHESIZE(int64_t, dataId, DataId);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	NoticeVisibleRangeDO() : BaseDO("t_notice_visible_range")
	{
		MYSQL_ADD_FIELD_PK("notice_id", "ll", noticeId);
		MYSQL_ADD_FIELD("data_type", "i", dataType);
		MYSQL_ADD_FIELD("data_id", "ll", dataId);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<NoticeVisibleRangeDO> PtrNoticeVisibleRangeDO;

#endif // !_NOTICE_VISIBLE_RANGE_DO_H_
