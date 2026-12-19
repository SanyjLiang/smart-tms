#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/22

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

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 列表的审核弹窗一次提交一辆挂车的审核结果。
class TrailerAuditDTO : public oatpp::DTO
{
    DTO_INIT(TrailerAuditDTO, DTO);

    API_DTO_FIELD_REQUIRE(Int64, bracketId, ZH_WORDS_GETTER("trailer.field.bracket-id"), true);
    API_DTO_FIELD_REQUIRE(Int32, auditStatus, ZH_WORDS_GETTER("trailer.field.audit-status"), true);

    // 原型中的备注可以省略，通过和驳回均适用。
    API_DTO_FIELD(String, auditRemark, ZH_WORDS_GETTER("trailer.field.audit-remark"), false, "");
};

#include OATPP_CODEGEN_END(DTO)
