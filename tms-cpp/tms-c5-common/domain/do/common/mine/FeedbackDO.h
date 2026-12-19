#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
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
#ifndef _FEEDBACK_DO_H_
#define _FEEDBACK_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Feedback data object, mapped to table t_feedback.
 */
class FeedbackDO : public BaseDO
{
	// Primary key, Feedback id
	MYSQL_SYNTHESIZE(int64_t, feedbackId, FeedbackId);
	// Feedback content
	MYSQL_SYNTHESIZE(string, feedbackContent, FeedbackContent);
	// Feedback attachment
	MYSQL_SYNTHESIZE(string, feedbackAttachment, FeedbackAttachment);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Department id
	MYSQL_SYNTHESIZE(int64_t, departmentId, DepartmentId);
	// Create user type
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// Create user type desc
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	FeedbackDO() : BaseDO("t_feedback")
	{
		MYSQL_ADD_FIELD_PK("feedback_id", "ll", feedbackId);
		MYSQL_ADD_FIELD_NULLABLE("feedback_content", "s", feedbackContent, true);
		MYSQL_ADD_FIELD_NULLABLE("feedback_attachment", "s", feedbackAttachment, true);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("department_id", "ll", departmentId);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<FeedbackDO> PtrFeedbackDO;

#endif // !_FEEDBACK_DO_H_
