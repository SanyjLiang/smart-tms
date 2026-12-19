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
#ifndef C8_APPROVAL_AUDIT_D_T_O_H
#define C8_APPROVAL_AUDIT_D_T_O_H


#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class ApprovalAuditDTO : public oatpp::DTO {
    DTO_INIT(ApprovalAuditDTO, DTO);
    DTO_FIELD(UInt64, instanceId);
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }
    DTO_FIELD(UInt64, currentTaskId);
    DTO_FIELD_INFO(currentTaskId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditTaskId");
        info->required = true;
    }

    DTO_FIELD(Int32, auditStatus);
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditDecision");
        info->required = true;
    }
    DTO_FIELD(String, auditRemark) = "";
    DTO_FIELD_INFO(auditRemark) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditRemark");
        info->required = false;
    }
    DTO_FIELD(String, extData) = "{}";
    DTO_FIELD_INFO(extData) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extData");
        info->required = false;
    }
};
class ApprovalAuditResultDTO : public oatpp::DTO {
    DTO_INIT(ApprovalAuditResultDTO, DTO);
    DTO_FIELD(UInt64, instanceId) = 3001;
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }
    DTO_FIELD(Int32, submittedAuditStatus) = 3;
    DTO_FIELD_INFO(submittedAuditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submittedAuditStatus");
        info->required = true;
    }
    DTO_FIELD(Boolean, persisted) = false;
    DTO_FIELD_INFO(persisted) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.persisted");
        info->required = true;
    }
};
#include OATPP_CODEGEN_END(DTO)

#endif // C8_APPROVAL_AUDIT_D_T_O_H
