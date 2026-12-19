#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#ifndef C4_COMMON_EMPLOYEE_NAME_DTO_H
#define C4_COMMON_EMPLOYEE_NAME_DTO_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class EmployeeNameDTO : public oatpp::DTO {
    DTO_INIT(EmployeeNameDTO, DTO);
    API_DTO_FIELD_REQUIRE(oatpp::UInt64, employeeId, ZH_WORDS_GETTER("employee.field.employeeId"), true);
    API_DTO_FIELD_REQUIRE(oatpp::String, actualName, ZH_WORDS_GETTER("employee.field.actualName"), true);
};

#include OATPP_CODEGEN_END(DTO)

#endif // C4_COMMON_EMPLOYEE_NAME_DTO_H
