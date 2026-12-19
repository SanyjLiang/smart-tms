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
#ifndef _FEEDBACK_MAPPER_H_
#define _FEEDBACK_MAPPER_H_

#include "Mapper.h"
#include "domain/do/feedback/FeedbackDO.h"

class FeedbackMapper : public Mapper<PtrFeedbackDO>
{
public:
    PtrFeedbackDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<FeedbackDO>();
        data->setFeedbackId(resultSet->getUInt64("feedback_id"));
        data->setFeedbackContent(resultSet->getString("feedback_content"));
        if (!resultSet->isNull("feedback_attachment"))
        {
            data->setFeedbackAttachment(resultSet->getString("feedback_attachment"));
        }
        data->setCreateUserId(resultSet->getUInt64("create_user_id"));
        data->setCreateUserName(resultSet->getString("create_user_name"));
        data->setDepartmentId(resultSet->getUInt64("department_id"));
        data->setCreateUserType(resultSet->getInt("create_user_type"));
        data->setCreateUserTypeDesc(resultSet->getString("create_user_type_desc"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        if (!resultSet->isNull("department_name"))
        {
            data->setDepartmentName(resultSet->getString("department_name"));
        }
        return data;
    }
};

#endif // !_FEEDBACK_MAPPER_H_
