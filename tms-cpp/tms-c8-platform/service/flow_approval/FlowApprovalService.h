#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 18:43:19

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
#ifndef C8_PLATFORM_FLOW_APPROVAL_SERVICE_H_
#define C8_PLATFORM_FLOW_APPROVAL_SERVICE_H_

#include <cstdint>
#include <string>

#include "domain/dto/flow_approval/PendingApprovalDTO.h"
#include "domain/query/flow_approval/PendingApprovalQuery.h"

enum class ApprovalAuditOutcome
{
    saved,
    notFound,
    forbidden,
    businessConflict,
    conflict
};

class FlowApprovalService
{
public:
    PendingApprovalPageDTO::Wrapper listPending(
        const PendingApprovalQuery::Wrapper& query,
        int64_t enterpriseId,
        const std::string& employeeId);

    ApprovalAuditOutcome audit(uint64_t instanceId, int64_t enterpriseId,
        uint64_t employeeId, uint64_t expectedTaskId, int32_t decision,
        const std::string& remark);
};

#endif // C8_PLATFORM_FLOW_APPROVAL_SERVICE_H_
