#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Your Name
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
#ifndef _NAME_LIST_VO_
#define _NAME_LIST_VO_

#include "../../GlobalInclude.h"
#include "../../dto/selection/OilCardNameDTO.h"
#include "../../dto/selection/DriverBankNameDTO.h"
#include "../../dto/selection/EmployeeNameDTO.h"

// FIX: List/String etc. are declared inside namespace oatpp.
// This using directive is required here (same as BaseJsonVO.h),
// otherwise JsonVO<List<...::Wrapper>> fails to resolve.
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * JsonVO wrapper for driver oil card name list response.
 * Response body: { "code": 10000, "message": "success", "data": [...] }
 */
class OilCardNameListJsonVO : public JsonVO<List<OilCardNameDTO::Wrapper>>
{
	DTO_INIT(OilCardNameListJsonVO, JsonVO<List<OilCardNameDTO::Wrapper>>);
};

/**
 * JsonVO wrapper for driver bank card name list response.
 * Response body: { "code": 10000, "message": "success", "data": [...] }
 */
class DriverBankNameListJsonVO : public JsonVO<List<DriverBankNameDTO::Wrapper>>
{
	DTO_INIT(DriverBankNameListJsonVO, JsonVO<List<DriverBankNameDTO::Wrapper>>);
};

/**
 * JsonVO wrapper for employee name list response.
 * Response body: { "code": 10000, "message": "success", "data": [...] }
 */
class EmployeeNameListJsonVO : public JsonVO<List<EmployeeNameDTO::Wrapper>>
{
	DTO_INIT(EmployeeNameListJsonVO, JsonVO<List<EmployeeNameDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NAME_LIST_VO_
