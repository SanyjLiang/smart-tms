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
#ifndef _OIL_CARD_QUERY_H_
#define _OIL_CARD_QUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Oil card name list query condition object.
 */
class OilCardQuery : public oatpp::DTO
{
	DTO_INIT(OilCardQuery, DTO);
	// Driver ID, required
	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("data-selection.field.driverId");
	}
	// Enterprise ID, optional
	DTO_FIELD(UInt64, enterpriseId);
	DTO_FIELD_INFO(enterpriseId) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("data-selection.field.enterpriseId");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OIL_CARD_QUERY_H_
