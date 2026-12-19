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
#ifndef C8_PENDING_APPROVAL_QUERY_H
#define C8_PENDING_APPROVAL_QUERY_H


#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class PendingApprovalQuery : public PageQuery {
    DTO_INIT(PendingApprovalQuery, PageQuery);
    // Optional keyword, up to 200 characters.
    DTO_FIELD(String, searchWord) = "";
    DTO_FIELD_INFO(searchWord) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.searchWord");
        info->required = false;
    }
    // Approval type, with 0 selecting all types.
    DTO_FIELD(Int32, flowType) = 0;
    DTO_FIELD_INFO(flowType) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowType");
        info->required = false;
    }
    // Optional creation range start, inclusive.
    DTO_FIELD(String, submitStartDate) = "";
    DTO_FIELD_INFO(submitStartDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submitStartDate");
        info->required = false;
    }
    // Optional creation range end, inclusive.
    DTO_FIELD(String, submitEndDate) = "";
    DTO_FIELD_INFO(submitEndDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submitEndDate");
        info->required = false;
    }

    DTO_FIELD(String, createDate) = "";
    DTO_FIELD_INFO(createDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.createDate");
        info->required = false;
    }
};
#include OATPP_CODEGEN_END(DTO)

#endif // C8_PENDING_APPROVAL_QUERY_H
