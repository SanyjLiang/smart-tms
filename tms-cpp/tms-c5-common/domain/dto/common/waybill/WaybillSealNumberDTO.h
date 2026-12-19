#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillSealNumberDTO : public oatpp::DTO
{
	DTO_INIT(WaybillSealNumberDTO, DTO);

	// Waybill ID, the field name follows the c8 contract
	DTO_FIELD(Int64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill-seal-number.field.waybill_id");
		info->required = true;
	}
	// New lead seal number
	DTO_FIELD(String, leadSealNumber);
	DTO_FIELD_INFO(leadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill-seal-number.field.lead_seal_number");
		info->required = true;
	}
	// Lead seal number read by the client, optional, it guards concurrent changes
	DTO_FIELD(String, previousLeadSealNumber);
	DTO_FIELD_INFO(previousLeadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill-seal-number.field.lead_seal_number");
		info->required = false;
	}
public:
	// Validate the request body, an empty string means valid.
	std::string validate() const
	{
		if (!waybillId || waybillId.getValue(0) <= 0)
			return "waybillId must be greater than 0.";
		if (!leadSealNumber ||
			leadSealNumber->find_first_not_of(" \t\r\n") == std::string::npos)
			return "leadSealNumber is required.";
		if (leadSealNumber->size() > 1000)
			return "leadSealNumber must not exceed 1000 characters.";
		if (previousLeadSealNumber && previousLeadSealNumber->size() > 1000)
			return "previousLeadSealNumber must not exceed 1000 characters.";
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
