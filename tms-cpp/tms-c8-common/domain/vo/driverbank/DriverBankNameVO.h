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
#ifndef _DRIVER_BANK_NAME_VO_H_
#define _DRIVER_BANK_NAME_VO_H_

#include "../../GlobalInclude.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver bank card name list item view object.
 */
class DriverBankNameVO : public oatpp::DTO
{
	DTO_INIT(DriverBankNameVO, DTO);
	// Bank card ID
	DTO_FIELD(UInt64, bankId) = 2001;
	DTO_FIELD_INFO(bankId) {
		info->description = ZH_WORDS_GETTER("data-selection.field.bankId");
	}
	// Bank name
	DTO_FIELD(String, bankName) = "";
	DTO_FIELD_INFO(bankName) {
		info->description = ZH_WORDS_GETTER("data-selection.field.bankName");
	}
};

/**
 * DriverBankNameVO list response wrapper.
 */
class DriverBankNameVOListVO : public JsonVO<oatpp::List<DriverBankNameVO::Wrapper>>
{
	DTO_INIT(DriverBankNameVOListVO, JsonVO<oatpp::List<DriverBankNameVO::Wrapper>>);
public:
	// Instantiate the data list in constructor
	DriverBankNameVOListVO() {
		this->data = {};
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_BANK_NAME_VO_H_
