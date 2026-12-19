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
#include "FeedbackService.h"
#include "service/ServiceSupport.h"
#include "dao/common/dataselection/EmployeeDAO.h"
#include "dao/driver/DriverDAO.h"
#include "dao/common/mine/FeedbackDAO.h"
#include "id/SnowFlake.h"

std::string FeedbackService::addFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveActor(payload, actor)) return "";
    int64_t departmentId = 0;
    if (service_support::isEmployee(actor))
    {
        auto employee = EmployeeDAO().queryById(actor.actorId, actor.enterpriseId);
        if (!employee) return "";
        departmentId = employee->getDepartmentId();
    }

    FeedbackDO data;
    data.setFeedbackId(static_cast<int64_t>(SnowFlake::getInstance()->nextId()));
    data.setFeedbackContent(dto->content);
    data.setFeedbackAttachment(service_support::joinFileKeys(dto->imageUrlList));
    data.setCreateUserId(actor.actorId);
    data.setCreateUserName(actor.actualName);
    data.setDepartmentId(departmentId);
    data.setCreateUserType(actor.userType);
    data.setCreateUserTypeDesc(actor.userTypeDescription);
    data.setCreateTime(service_support::now());
    data.setUpdateTime(service_support::now());
    FeedbackDAO dao;
    return dao.insert(data) == 1 ? std::to_string(data.getFeedbackId()) : "";
}