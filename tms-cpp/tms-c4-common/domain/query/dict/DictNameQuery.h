#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/11/28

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
#ifndef _DICTNAMEQUERY_H_
#define _DICTNAMEQUERY_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of "query dictionary name list".
 */
class DictNameQuery : public oatpp::DTO
{
	DTO_INIT(DictNameQuery, oatpp::DTO);

	// dictionary type code, e.g. WAYBILL_VOUCHER_TYPE
	DTO_FIELD(oatpp::String, keyword);
	API_DTO_FIELD(oatpp::String, dictKeyCode, ZH_WORDS_GETTER("dict.field.key-code"), true, "WAYBILL_VOUCHER_TYPE");

public:
	/**
	 * Validate the query parameters.
	 * @return empty string when valid, otherwise the error message
	 */
	std::string validate() const
	{
		if (!dictKeyCode || dictKeyCode->empty())
			return "dictKeyCode must not be empty";
		if (dictKeyCode->size() > 50)
			return "dictKeyCode must not exceed 50 characters";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICTNAMEQUERY_H_
