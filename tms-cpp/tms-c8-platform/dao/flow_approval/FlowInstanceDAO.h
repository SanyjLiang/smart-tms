#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 17:35:59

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
#ifndef C8_PLATFORM_FLOW_INSTANCE_DAO_H_
#define C8_PLATFORM_FLOW_INSTANCE_DAO_H_

#include <cstdint>
#include <list>
#include <string>
#include <vector>

#include "BaseDAO.h"
#include "domain/do/flow_approval/FlowInstanceDO.h"
#include "domain/do/flow_approval/FlowInstanceTaskDO.h"
#include "domain/do/flow_approval/FlowInstanceTaskRecordDO.h"
#include "domain/query/flow_approval/PendingApprovalQuery.h"

struct PendingApprovalRow
{
    PtrFlowInstanceDO instance;
    std::string initiatorName;
};

class FlowInstanceDAO : public BaseDAO
{
public:
    uint64_t countPending(const PendingApprovalQuery::Wrapper& query,
        int64_t enterpriseId, const std::string& employeeId);

    std::list<PendingApprovalRow> selectPendingWithPage(
        const PendingApprovalQuery::Wrapper& query,
        int64_t enterpriseId, const std::string& employeeId);

    PtrFlowInstanceDO lockInstance(uint64_t instanceId, int64_t enterpriseId);
    std::vector<std::shared_ptr<FlowInstanceTaskDO>> lockTasks(
        uint64_t instanceId, int64_t enterpriseId, uint64_t flowId);
    void finishTask(uint64_t instanceTaskId, int32_t status, const std::string& remark);
    void insertAuditRecord(const FlowInstanceTaskRecordDO& record);
    void moveToTask(uint64_t instanceId, const FlowInstanceTaskDO& task);
    void finishInstance(uint64_t instanceId, int32_t status);
    bool finalizeLinkedBusiness(int32_t flowType, uint64_t businessId,
        uint64_t instanceId, int64_t enterpriseId, int32_t status);
    void addRejectedWaitHandle(uint64_t initiatorId, int32_t flowType);

private:
    std::string buildPendingCondition(const PendingApprovalQuery::Wrapper& query,
        int64_t enterpriseId, const std::string& employeeId, SqlParams& params);
};

#endif // C8_PLATFORM_FLOW_INSTANCE_DAO_H_
