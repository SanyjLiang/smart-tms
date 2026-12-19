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
#ifndef _MODIFY_LOAD_UNLOAD_DTO_
#define _MODIFY_LOAD_UNLOAD_DTO_

#include "AddLoadUnloadDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the endpoint "modify load / unload record".
 * It carries the voucher ID of the record to modify plus all editable fields.
 */
class ModifyLoadUnloadDTO : public AddLoadUnloadDTO
{
	DTO_INIT(ModifyLoadUnloadDTO, AddLoadUnloadDTO);

	// Voucher ID of the record to modify
	DTO_FIELD(Int64, voucherId) = 20001;
	DTO_FIELD_INFO(voucherId) {
		info->description = ZH_WORDS_GETTER("waybill.field.voucherId");
		info->required = true;
	}

public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		const std::string baseMessage = AddLoadUnloadDTO::validate();
		if (!baseMessage.empty())
			return baseMessage;
		if (!voucherId || voucherId <= 0)
			return "voucherId invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_MODIFY_LOAD_UNLOAD_DTO_
