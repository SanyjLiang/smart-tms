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
#ifndef _NOTICE_VISIBLE_RANGE_DO_H_
#define _NOTICE_VISIBLE_RANGE_DO_H_

#include "../DoInclude.h"

class NoticeVisibleRangeDO : public BaseDO
{
    // Notice ID
    MYSQL_SYNTHESIZE(uint64_t, noticeId, NoticeId);
    // Audience type: 1 for employees, 2 for departments
    MYSQL_SYNTHESIZE(int, dataType, DataType);
    // Employee or department ID
    MYSQL_SYNTHESIZE(uint64_t, dataId, DataId);
    // Creation time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    NoticeVisibleRangeDO() : BaseDO("t_notice_visible_range")
    {
        // The unique key consists of notice_id, data_type, and data_id.
        MYSQL_ADD_FIELD_NULLABLE("notice_id", "ull", noticeId, false);
        MYSQL_ADD_FIELD_NULLABLE("data_type", "i", dataType, false);
        MYSQL_ADD_FIELD_NULLABLE("data_id", "ull", dataId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<NoticeVisibleRangeDO> PtrNoticeVisibleRangeDO;

#endif // !_NOTICE_VISIBLE_RANGE_DO_H_
