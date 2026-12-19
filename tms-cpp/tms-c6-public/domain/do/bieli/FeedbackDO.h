#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef TMS_C6_FEEDBACK_DO_H
#define TMS_C6_FEEDBACK_DO_H

#include "../DoInclude.h"
#include <cstdint>

class FeedbackDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, feedbackId, FeedbackId);
    MYSQL_SYNTHESIZE(std::string, feedbackContent, FeedbackContent);
    MYSQL_SYNTHESIZE(std::string, feedbackAttachment, FeedbackAttachment);
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int64_t, departmentId, DepartmentId);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    FeedbackDO() : BaseDO("t_feedback")
    {
        MYSQL_ADD_FIELD_PK("feedback_id", "ull", feedbackId);
        MYSQL_ADD_FIELD_NULLABLE("feedback_content", "s", feedbackContent, true);
        MYSQL_ADD_FIELD_NULLABLE("feedback_attachment", "s", feedbackAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("department_id", "ll", departmentId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, false);
    }
};

using PtrFeedbackDO = std::shared_ptr<FeedbackDO>;

#endif // TMS_C6_FEEDBACK_DO_H
