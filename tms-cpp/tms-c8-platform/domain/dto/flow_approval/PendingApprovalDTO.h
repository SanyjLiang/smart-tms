#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8
 @Date: 2026/11/21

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
#ifndef C8_PENDING_APPROVAL_D_T_O_H
#define C8_PENDING_APPROVAL_D_T_O_H


#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class ApprovalSummaryFieldDTO : public oatpp::DTO {
    DTO_INIT(ApprovalSummaryFieldDTO, DTO);

    DTO_FIELD(String, label);
    DTO_FIELD_INFO(label) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.summaryLabel");
        info->required = true;
    }

    DTO_FIELD(String, value);
    DTO_FIELD_INFO(value) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.summaryValue");
        info->required = true;
    }
};

class PendingApprovalDTO : public oatpp::DTO {
    DTO_INIT(PendingApprovalDTO, DTO);

    DTO_FIELD(UInt64, instanceId);
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }

    DTO_FIELD(Int32, flowType);
    DTO_FIELD_INFO(flowType) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowType");
        info->required = true;
    }

    DTO_FIELD(Int32, auditStatus);
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditStatus");
        info->required = true;
    }

    DTO_FIELD(String, initiatorName);
    DTO_FIELD_INFO(initiatorName) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.initiatorName");
        info->required = true;
    }

    DTO_FIELD(UInt64, currentTaskId);
    DTO_FIELD_INFO(currentTaskId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskId");
        info->required = true;
    }

    DTO_FIELD(String, currentTaskName);
    DTO_FIELD_INFO(currentTaskName) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskName");
        info->required = true;
    }

    DTO_FIELD(String, currentHandlerNames);
    DTO_FIELD_INFO(currentHandlerNames) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentHandlerNames");
        info->required = true;
    }

    DTO_FIELD(String, createTime);
    DTO_FIELD_INFO(createTime) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.createTime");
        info->required = true;
    }

    DTO_FIELD(List<ApprovalSummaryFieldDTO::Wrapper>, summaryFields);
    DTO_FIELD_INFO(summaryFields) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.summaryFields");
        info->required = true;
    }
};
class PendingApprovalPageDTO : public PageDTO<PendingApprovalDTO::Wrapper> {
    DTO_INIT(PendingApprovalPageDTO, PageDTO<PendingApprovalDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)

#endif // C8_PENDING_APPROVAL_D_T_O_H
