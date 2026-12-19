#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: [Author Name]
 @Date: [YYYY/MM/DD HH:MM:SS]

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
#ifndef _FEEDBACKDO_H_
#define _FEEDBACKDO_H_

#include "../DoInclude.h"
#include <cstdint>

//意见反馈表 t_feedback 的数据对象（已按 c8 统一后的新表结构对齐）
class FeedbackDO : public BaseDO {
    // 反馈主键
    MYSQL_SYNTHESIZE(uint64_t, feedbackId, FeedbackId);
    // 反馈内容
    MYSQL_SYNTHESIZE(std::string, feedbackContent, FeedbackContent);
    // 反馈图片，存图片URL列表的JSON字符串
    MYSQL_SYNTHESIZE(std::string, feedbackAttachment, FeedbackAttachment);
    // 提交人ID
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    // 提交人名称
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    // 提交人所属部门ID
    MYSQL_SYNTHESIZE(uint64_t, departmentId, DepartmentId);
    // 提交人类型
    MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
    // 提交人类型描述
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    // 创建时间
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // 更新时间
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    FeedbackDO() : BaseDO("t_feedback") {
        MYSQL_ADD_FIELD_PK("feedback_id", "ull", feedbackId);
        MYSQL_ADD_FIELD("feedback_content", "s", feedbackContent);
        MYSQL_ADD_FIELD_NULLABLE("feedback_attachment", "s", feedbackAttachment, true);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("department_id", "ull", departmentId);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<FeedbackDO> PtrFeedbackDO;

#endif // !_FEEDBACKDO_H_
