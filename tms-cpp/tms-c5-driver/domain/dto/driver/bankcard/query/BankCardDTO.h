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
#ifndef _BANKCARD_DTO_
#define _BANKCARD_DTO_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 银行卡数据传输对象（列表展示、详情查询共用）
 */
class BankCardDTO : public oatpp::DTO {
	DTO_INIT(BankCardDTO, DTO);
	// 银行卡ID
	API_DTO_FIELD_DEFAULT(String, bankCardId, ZH_WORDS_GETTER("bankcard.field.bankCardId"));
	// 关联司机ID
	API_DTO_FIELD_DEFAULT(String, driverId, ZH_WORDS_GETTER("bankcard.field.driverId"));
	// 开户名
	API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("bankcard.field.accountName"));
	// 银行账号
	API_DTO_FIELD_DEFAULT(String, bankAccount, ZH_WORDS_GETTER("bankcard.field.bankAccount"));
	// 银行名称
	API_DTO_FIELD_DEFAULT(String, bankName, ZH_WORDS_GETTER("bankcard.field.bankName"));
	// 支行名称
	API_DTO_FIELD_DEFAULT(String, branchName, ZH_WORDS_GETTER("bankcard.field.branchName"));
	// 是否默认：0-否 1-是
	API_DTO_FIELD_DEFAULT(Int32, isDefault, ZH_WORDS_GETTER("bankcard.field.isDefault"));
	// 是否为纳税人信息：0-否 1-是
	API_DTO_FIELD_DEFAULT(Int32, isTaxpayerInfo, ZH_WORDS_GETTER("bankcard.field.isTaxpayerInfo"));
	// 银行卡正面图片地址
	API_DTO_FIELD_DEFAULT(String, cardFrontImg, ZH_WORDS_GETTER("bankcard.field.cardFrontImg"));
};

/**
 * 银行卡列表数据传输对象
 */
class BankCardListDTO : public oatpp::DTO {
	DTO_INIT(BankCardListDTO, DTO);
	// 银行卡列表
	API_DTO_FIELD_DEFAULT(oatpp::List<BankCardDTO::Wrapper>, list, ZH_WORDS_GETTER("bankcard.field.list"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BANKCARD_DTO_
