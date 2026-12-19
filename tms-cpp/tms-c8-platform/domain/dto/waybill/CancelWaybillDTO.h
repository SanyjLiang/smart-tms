#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 15:00:00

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
#ifndef _CANCEL_WAYBILL_DTO_
#define _CANCEL_WAYBILL_DTO_

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the endpoint "cancel waybill".
 * The fields are exactly the fields of the cancel form: the waybill to cancel
 * It is sent in the request body of the PUT endpoint.
 */
class CancelWaybillDTO : public oatpp::DTO
{
	DTO_INIT(CancelWaybillDTO, DTO);

	// Waybill id, primary key of table t_waybill
	DTO_FIELD(UInt64, waybillId) = 1900000000000000001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
		info->required = true;
	}


public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		if (!waybillId || waybillId.getValue(0) == 0)
			return "waybillId invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CANCEL_WAYBILL_DTO_
