/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
 @Date: 2026/11/28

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
#include "stdafx.h"
#include "FeedbackDAO.h"

namespace
{
    class FeedbackMapper : public Mapper<PtrFeedbackDO>
    {
    public:
        PtrFeedbackDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<FeedbackDO>();
            data->setFeedbackId(rs->getInt64("feedback_id"));
            data->setFeedbackContent(rs->getString("feedback_content"));
            data->setFeedbackAttachment(rs->getString("feedback_attachment"));
            data->setCreateUserId(rs->getInt64("create_user_id"));
            data->setCreateUserName(rs->getString("create_user_name"));
            data->setDepartmentId(rs->getInt64("department_id"));
            data->setCreateUserType(rs->getInt("create_user_type"));
            data->setCreateUserTypeDesc(rs->getString("create_user_type_desc"));
            return data;
        }
    };
}

PtrFeedbackDO FeedbackDAO::queryById(int64_t feedbackId)
{
    const std::string sql = "SELECT feedback_id,feedback_content,feedback_attachment,create_user_id,create_user_name,department_id,create_user_type,create_user_type_desc "
                            "FROM t_feedback WHERE feedback_id=?";
    return sqlSession->executeQueryOne<PtrFeedbackDO>(sql, FeedbackMapper(), "%ll", feedbackId);
}
