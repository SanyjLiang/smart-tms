#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#ifndef _MODIFY_LEAD_SEAL_DTO_
#define _MODIFY_LEAD_SEAL_DTO_

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the endpoint "modify lead seal number".
 * The lead seal number is stored in t_waybill.lead_seal_number.
 */
class ModifyLeadSealDTO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealDTO, DTO);

	// Waybill ID
	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
		info->required = true;
	}

	// New lead seal number
	DTO_FIELD(String, leadSealNumber) = "";
	DTO_FIELD_INFO(leadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.leadSealNumber");
		info->required = true;
	}

	// Previous lead seal number, used for optimistic locking
	DTO_FIELD(String, previousLeadSealNumber) = "";
	DTO_FIELD_INFO(previousLeadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.previousLeadSealNumber");
	}

public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		if (!waybillId || waybillId <= 0)
			return "waybillId invalidate.";
		if (!leadSealNumber || leadSealNumber->empty())
			return "leadSealNumber invalidate.";
		if (leadSealNumber->size() > 1000)
			return "leadSealNumber invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_MODIFY_LEAD_SEAL_DTO_
