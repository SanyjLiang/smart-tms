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
#ifndef _DRIVER_BANK_NAME_DTO_
#define _DRIVER_BANK_NAME_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response item of driver bank card name list.
 * Fields map one-to-one to columns of table t_driver_bank.
 * Field default values act as Swagger response examples.
 */
class DriverBankNameDTO : public oatpp::DTO
{
	DTO_INIT(DriverBankNameDTO, DTO);

	// 银行卡 ID（t_driver_bank.bank_id）
	DTO_FIELD(UInt64, bankId) = 2001ULL;
	DTO_FIELD_INFO(bankId) {
		info->description = ZH_WORDS_GETTER("namelist.field.bank_id");
	}

	// 银行名称（t_driver_bank.bank_name）
	DTO_FIELD(String, bankName) = "";
	DTO_FIELD_INFO(bankName) {
		info->description = ZH_WORDS_GETTER("namelist.field.bank_name");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_BANK_NAME_DTO_
