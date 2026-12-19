#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/22 10:00:00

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
#ifndef _CASHEXPENSE_VO_
#define _CASHEXPENSE_VO_

#include "../../GlobalInclude.h"
#include "../../dto/cashexpense/CashExpenseDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Response wrapper for a single cash expense record.
class CashExpenseJsonVO : public JsonVO<CashExpenseDTO::Wrapper>
{
    DTO_INIT(CashExpenseJsonVO, JsonVO<CashExpenseDTO::Wrapper>);
};

// Response wrapper for a page of cash expense records.
class CashExpensePageJsonVO : public JsonVO<CashExpensePageDTO::Wrapper>
{
    DTO_INIT(CashExpensePageJsonVO, JsonVO<CashExpensePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CASHEXPENSE_VO_
