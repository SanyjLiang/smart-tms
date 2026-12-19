#pragma once
#ifndef C4_COMMON_FEEDBACK_DO_H
#define C4_COMMON_FEEDBACK_DO_H

#include "../DoInclude.h"
#include <cstdint>

class FeedbackDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, feedbackId, FeedbackId);
    MYSQL_SYNTHESIZE(std::string, feedbackContent, FeedbackContent);
    MYSQL_SYNTHESIZE(std::string, feedbackAttachment, FeedbackAttachment);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::int64_t, departmentId, DepartmentId);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    FeedbackDO() : BaseDO("t_feedback")
    {
        MYSQL_ADD_FIELD_PK("feedback_id", "ll", feedbackId);
        MYSQL_ADD_FIELD_NULLABLE("feedback_content", "s", feedbackContent, true);
        MYSQL_ADD_FIELD_NULLABLE("feedback_attachment", "s", feedbackAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("department_id", "ll", departmentId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }

    FeedbackDO(FeedbackDO&&) = delete;
    FeedbackDO& operator=(FeedbackDO&&) = delete;
};

using PtrFeedbackDO = std::shared_ptr<FeedbackDO>;

#endif // C4_COMMON_FEEDBACK_DO_H
