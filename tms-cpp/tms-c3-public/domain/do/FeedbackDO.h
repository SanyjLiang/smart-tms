#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/11/23 19:30:00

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
#ifndef _FEEDBACK_DO_
#define _FEEDBACK_DO_

#include "DoInclude.h"

/**
 * Feedback data object, maps table t_feedback.
 */
class FeedbackDO : public BaseDO
{
	// Primary key, bigint
	MYSQL_SYNTHESIZE(uint64_t, feedbackId, FeedbackId);
	// Feedback content, varchar(500), nullable
	MYSQL_SYNTHESIZE(string, feedbackContent, FeedbackContent);
	// Feedback attachment, varchar(500), nullable
	MYSQL_SYNTHESIZE(string, feedbackAttachment, FeedbackAttachment);
	// Creator id, bigint
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator name, varchar(50)
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Department id, bigint
	MYSQL_SYNTHESIZE(uint64_t, departmentId, DepartmentId);
	// Creator type, tinyint
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// Creator type description, varchar(100)
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Create time, datetime
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time, datetime
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	FeedbackDO() : BaseDO("t_feedback")
	{
		MYSQL_ADD_FIELD_PK("feedback_id", "ull", feedbackId);
		MYSQL_ADD_FIELD_NULLABLE("feedback_content", "s", feedbackContent, true);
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

#endif // !_FEEDBACK_DO_
