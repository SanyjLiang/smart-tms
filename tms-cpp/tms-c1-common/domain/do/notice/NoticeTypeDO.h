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
#include <cstdint>

// ∂‘”¶±Ì£∫t_notice_type
class NoticeTypeDO : public BaseDO {
    MYSQL_SYNTHESIZE(int64_t, noticeTypeId, NoticeTypeId);
    MYSQL_SYNTHESIZE(string, noticeTypeName, NoticeTypeName);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
    NoticeTypeDO() : BaseDO("t_notice_type") {
        MYSQL_ADD_FIELD_PK("notice_type_id", "ll", noticeTypeId);
        MYSQL_ADD_FIELD("notice_type_name", "s", noticeTypeName);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<NoticeTypeDO> PtrNoticeTypeDO;
