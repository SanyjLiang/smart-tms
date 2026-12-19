#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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
#ifndef _EMPLOYEE_QUERY_H_
#define _EMPLOYEE_QUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Employee name list query condition object.
 */
class EmployeeQuery : public oatpp::DTO
{
	DTO_INIT(EmployeeQuery, DTO);
	// Employee actual name, fuzzy keyword, optional
	DTO_FIELD(String, actualName);
	DTO_FIELD_INFO(actualName) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("data-selection.field.actualName");
	}
	// Department ID, optional
	DTO_FIELD(UInt64, departmentId);
	DTO_FIELD_INFO(departmentId) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("data-selection.field.departmentId");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_EMPLOYEE_QUERY_H_
