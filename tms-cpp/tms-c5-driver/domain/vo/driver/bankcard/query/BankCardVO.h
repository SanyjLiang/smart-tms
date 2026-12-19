#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mo~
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
#ifndef _BANKCARD_VO_
#define _BANKCARD_VO_
#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/driver/bankcard/query/BankCardDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 单条银行卡详情返回结果
 */
class BankCardJsonVO : public JsonVO<BankCardDTO::Wrapper> {
	DTO_INIT(BankCardJsonVO, JsonVO<BankCardDTO::Wrapper>);
};

/**
 * 司机银行卡列表返回结果
 */
class BankCardListJsonVO : public JsonVO<BankCardListDTO::Wrapper> {
	DTO_INIT(BankCardListJsonVO, JsonVO<BankCardListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BANKCARD_VO_
