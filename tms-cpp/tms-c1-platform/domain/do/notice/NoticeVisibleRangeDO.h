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

// 对应表：t_notice_visible_range
// 真实主键是复合键 (notice_id, data_type, data_id)，这里按 notice_id 注册
class NoticeVisibleRangeDO : public BaseDO {
    MYSQL_SYNTHESIZE(int, noticeId, NoticeId);
    MYSQL_SYNTHESIZE(int, dataType, DataType);
    MYSQL_SYNTHESIZE(int, dataId, DataId);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
    NoticeVisibleRangeDO() : BaseDO("t_notice_visible_range") {
        MYSQL_ADD_FIELD_PK("notice_id", "i", noticeId);
        MYSQL_ADD_FIELD("data_type", "i", dataType);
        MYSQL_ADD_FIELD("data_id", "i", dataId);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<NoticeVisibleRangeDO> PtrNoticeVisibleRangeDO;
