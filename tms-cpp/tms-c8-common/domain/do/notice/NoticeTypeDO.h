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
#ifndef _NOTICE_TYPE_DO_H_
#define _NOTICE_TYPE_DO_H_

#include "../DoInclude.h"

class NoticeTypeDO : public BaseDO
{
    // Notice type ID
    MYSQL_SYNTHESIZE(uint64_t, noticeTypeId, NoticeTypeId);
    // Notice type name
    MYSQL_SYNTHESIZE(string, noticeTypeName, NoticeTypeName);
    // Creation time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // Last update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    NoticeTypeDO() : BaseDO("t_notice_type")
    {
        MYSQL_ADD_FIELD_PK("notice_type_id", "ull", noticeTypeId);
        MYSQL_ADD_FIELD_NULLABLE("notice_type_name", "s", noticeTypeName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }
};

typedef std::shared_ptr<NoticeTypeDO> PtrNoticeTypeDO;

#endif // !_NOTICE_TYPE_DO_H_
