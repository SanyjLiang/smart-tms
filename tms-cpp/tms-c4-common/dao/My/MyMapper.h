#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "Mapper.h"
#include "domain/do/pb/FeedbackDO.h"
#include "domain/do/pb/SystemConfigDO.h"

class AgreementMapper : public Mapper<PtrSystemConfigDO> {
public:
    PtrSystemConfigDO mapper(sql::ResultSet* row) const override {
        auto config = std::make_shared<SystemConfigDO>();
        config->setConfigName(row->getString("config_name").asStdString());
        config->setConfigValue(row->getString("config_value").asStdString());
        config->setCreateTime(row->getString("created_date").asStdString());
        config->setUpdateTime(row->getString("updated_date").asStdString());
        return config;
    }
};

class FeedbackAuthorMapper : public Mapper<PtrFeedbackDO> {
public:
    PtrFeedbackDO mapper(sql::ResultSet* row) const override {
        auto feedback = std::make_shared<FeedbackDO>();
        feedback->setCreateUserId(row->getInt64("user_id"));
        feedback->setCreateUserName(row->getString("user_name").asStdString());
        feedback->setDepartmentId(row->getInt64("department_id"));
        feedback->setCreateUserType(row->getInt("user_type"));
        return feedback;
    }
};
