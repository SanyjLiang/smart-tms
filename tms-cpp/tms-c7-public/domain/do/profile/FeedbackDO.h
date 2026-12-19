#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/24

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
#ifndef TMS_FEEDBACKDO_H
#define TMS_FEEDBACKDO_H

#include "../DoInclude.h"
#include <cstdint>

class FeedbackDO : public BaseDO
{
    // Database column: feedback_id.
    MYSQL_SYNTHESIZE(uint64_t, feedbackId, FeedbackId);
    // Database column: feedback_content.
    MYSQL_SYNTHESIZE(std::string, feedbackContent, FeedbackContent);
    // Database column: feedback_attachment.
    MYSQL_SYNTHESIZE(std::string, feedbackAttachment, FeedbackAttachment);
    // Database column: create_user_id.
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    // Database column: create_user_name.
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    // Database column: department_id.
    MYSQL_SYNTHESIZE(uint64_t, departmentId, DepartmentId);
    // Database column: create_user_type.
    MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
    // Database column: create_user_type_desc.
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    // Database column: create_time.
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // Database column: update_time.
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
public:
    FeedbackDO() : BaseDO("t_feedback")
    {
        MYSQL_ADD_FIELD_PK("feedback_id", "ull", feedbackId);
        MYSQL_ADD_FIELD_NULLABLE("feedback_content", "s", feedbackContent, true);
        MYSQL_ADD_FIELD_NULLABLE("feedback_attachment", "s", feedbackAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("department_id", "ull", departmentId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }
};

using PtrFeedbackDO = std::shared_ptr<FeedbackDO>;

#endif // TMS_FEEDBACKDO_H
