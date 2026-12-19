#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: esterlla
 @Date: 2026/11/25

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
#include <cstdint>

/**
 * 通知公告可见范围 DO，对应数据库表 t_notice_visible_range。
 * 表使用 notice_id、data_type、data_id 作为联合唯一键。
 * DAO 定位单条记录时，需同时使用这三个字段。
 */
class NoticeVisibleRangeDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, noticeId, NoticeId);
    // 可见对象类型，1 表示员工，2 表示部门。
    MYSQL_SYNTHESIZE(std::int32_t, dataType, DataType);
    MYSQL_SYNTHESIZE(std::int64_t, dataId, DataId);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    NoticeVisibleRangeDO() : BaseDO("t_notice_visible_range")
    {
        MYSQL_ADD_FIELD_NULLABLE("notice_id", "ll", noticeId, false);
        MYSQL_ADD_FIELD_NULLABLE("data_type", "i", dataType, false);
        MYSQL_ADD_FIELD_NULLABLE("data_id", "ll", dataId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

using PtrNoticeVisibleRangeDO = std::shared_ptr<NoticeVisibleRangeDO>;
