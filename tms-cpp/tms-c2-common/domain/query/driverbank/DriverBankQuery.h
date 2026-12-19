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
#ifndef _DRIVER_BANK_QUERY_H_
#define _DRIVER_BANK_QUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver bank card name list query condition object.
 */
class DriverBankQuery : public oatpp::DTO
{
	DTO_INIT(DriverBankQuery, DTO);
	// Driver ID, required
	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("data-selection.field.driverId");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_BANK_QUERY_H_
