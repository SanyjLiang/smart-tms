#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8 interface contract draft
 @Date: 2026/11/20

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
#ifndef C8_FLOW_APPROVAL_CONTROLLER_H
#define C8_FLOW_APPROVAL_CONTROLLER_H

#include "domain/vo/BaseJsonVO.h"
using namespace oatpp;
#include "domain/query/flow_approval/PendingApprovalQuery.h"
#include "domain/vo/flow_approval/ApprovalVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("flow-approval.tag")

class FlowApprovalController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FlowApprovalController);
public:
    // Document the query and its responses.
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("flow-approval.pending.summary"),
        queryPendingApprovals, PendingApprovalPageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(PendingApprovalQuery);
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        info->description = ZH_WORDS_GETTER("flow-approval.pending.description");
        info->responses[Status::CODE_200].addExample("default", PendingApprovalPageJsonVO::createShared());
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET,
        "/app/platform/flow-approval/query-pending",
        queryPendingApprovals,
        QUERIES(QueryParams, queryParams),
        API_HANDLER_RESP_VO(execQueryPending(queryParams, authObject->getPayload()));
    );

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("flow-approval.audit.summary"),
        auditApproval, ApprovalAuditJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("flow-approval.audit.description");
        auto saved = ApprovalAuditJsonVO::createShared();
        saved->data->persisted = true;
        info->responses[Status::CODE_200].addExample("default", saved);
        auto example = ApprovalAuditDTO::createShared();
        example->instanceId = 3001;
        example->currentTaskId = 401;
        example->auditStatus = 3;
        example->auditRemark = ZH_WORDS_GETTER("flow-approval.audit.exampleRemark");
        info->body.addExample("approve", example);
        auto rejected = ApprovalAuditDTO::createShared();
        rejected->instanceId = 3001;
        rejected->currentTaskId = 401;
        rejected->auditStatus = 4;
        rejected->auditRemark = ZH_WORDS_GETTER("flow-approval.audit.rejectRemark");
        info->body.addExample("reject", rejected);
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST,
        "/app/platform/flow-approval/audit",
        auditApproval,
        BODY_DTO(ApprovalAuditDTO::Wrapper, dto),
        execAudit(dto, authObject->getPayload())
    );

private:
    PendingApprovalPageJsonVO::Wrapper execQueryPending(
        const QueryParams& params, const PayloadDTO& payload);
    ApprovalAuditJsonVO::Wrapper execAudit(
        const ApprovalAuditDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // C8_FLOW_APPROVAL_CONTROLLER_H
