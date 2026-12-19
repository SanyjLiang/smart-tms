#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:17:41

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
#ifndef _BANKNAME_DTO_
#define _BANKNAME_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 开户名+银行帐号数据传输对象
 */
class DriverBankInfoListDTO : public oatpp::DTO
{
	DTO_INIT(DriverBankInfoListDTO, DTO);
	// 定义 开户名+银行帐号 DTO变量
	API_DTO_FIELD_DEFAULT(UInt64, bankId, ZH_WORDS_GETTER("data_selection.field.bankId"));
	API_DTO_FIELD_DEFAULT(String, bankName, ZH_WORDS_GETTER("data_selection.field.bankName"));

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BANKNAME_DTO_