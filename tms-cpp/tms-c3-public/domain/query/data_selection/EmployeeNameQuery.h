#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/20 20:35:00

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
#ifndef _EMPLOYEE_NAME_QUERY_
#define _EMPLOYEE_NAME_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the employee name list.
 * Both fields are optional conditions and are combined with AND.
 */
class EmployeeNameQuery : public oatpp::DTO
{
    DTO_INIT(EmployeeNameQuery, DTO);
    // Department id condition, 0 means all departments
    DTO_FIELD(UInt64, departmentId);
    DTO_FIELD_INFO(departmentId) {
        info->description = ZH_WORDS_GETTER("data_selection.field.department_id");
    }
    // Employee name keyword, matched by fuzzy search
    DTO_FIELD(String, actualName);
    DTO_FIELD_INFO(actualName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.actual_name");
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_EMPLOYEE_NAME_QUERY_
