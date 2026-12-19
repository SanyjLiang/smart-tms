/* Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License. */
#include "stdafx.h"
#include "FeedbackDAO.h"
#include "FeedbackMapper.h"
std::list<FeedbackDO> FeedbackDAO::selectEmployee(int64_t userId)
{
    return sqlSession->executeQuery<FeedbackDO>(
        "SELECT employee_id, department_id, actual_name FROM t_employee "
        "WHERE employee_id = ? AND deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0",
        FeedbackEmployeeMapper(), "%ll", userId);
}
bool FeedbackDAO::insertFeedback(const FeedbackDO& data)
{
    return sqlSession->executeUpdate(
        "INSERT INTO t_feedback (feedback_id, feedback_content, feedback_attachment, "
        "create_user_id, create_user_name, department_id, create_user_type, create_user_type_desc) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?)", "%ull%s%s%ll%s%ll%i%s",
        data.getFeedbackId(), data.getFeedbackContent(), data.getFeedbackAttachment(),
        data.getCreateUserId(), data.getCreateUserName(), data.getDepartmentId(),
        data.getCreateUserType(), data.getCreateUserTypeDesc()) == 1;
}
