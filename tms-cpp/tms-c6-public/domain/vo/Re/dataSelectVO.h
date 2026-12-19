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
#ifndef _DATA_SELECT_VO_
#define _DATA_SELECT_VO_
#include "../../GlobalInclude.h"
#include "../../dto/Re/DataSelectDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class VehicleNamePageJsonVO : public JsonVO<VehicleNamePageDTO::Wrapper>
{
	DTO_INIT(VehicleNamePageJsonVO, JsonVO<VehicleNamePageDTO::Wrapper>);
};

class EmployeeNameListJsonVO : public JsonVO<List<EmployeeNameDTO::Wrapper>>
{
	DTO_INIT(EmployeeNameListJsonVO, JsonVO<List<EmployeeNameDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DATA_SELECT_VO_
