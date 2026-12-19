#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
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
#ifndef _DATA_SELECT_DTO_
#define _DATA_SELECT_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Vehicle name data transfer object
class VehicleNameDTO : public oatpp::DTO
{
	DTO_INIT(VehicleNameDTO, DTO);
	// Vehicle ID
	API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("data-selection.field.vehicleId"));
	// Vehicle number
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("data-selection.field.vehicleNumber"));
};

// Vehicle name pagination data transfer object
class VehicleNamePageDTO : public PageDTO<VehicleNameDTO::Wrapper>
{
	DTO_INIT(VehicleNamePageDTO, PageDTO<VehicleNameDTO::Wrapper>);
};

// Employee name data transfer object
class EmployeeNameDTO : public oatpp::DTO
{
	DTO_INIT(EmployeeNameDTO, DTO);
	// Employee ID
	API_DTO_FIELD_DEFAULT(Int64, employeeId, ZH_WORDS_GETTER("data-selection.field.employeeId"));
	// Employee name
	API_DTO_FIELD_DEFAULT(String, actualName, ZH_WORDS_GETTER("data-selection.field.actualName"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DATA_SELECT_DTO_
