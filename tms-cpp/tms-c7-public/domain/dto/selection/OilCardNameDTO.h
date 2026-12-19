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
#ifndef _OIL_CARD_NAME_DTO_
#define _OIL_CARD_NAME_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response item of driver oil card name list.
 * Fields map one-to-one to columns of table t_oil_card.
 * Field default values act as Swagger response examples.
 */
class OilCardNameDTO : public oatpp::DTO
{
	DTO_INIT(OilCardNameDTO, DTO);

	// 油卡 ID（t_oil_card.oil_card_id）
	DTO_FIELD(UInt64, oilCardId) = 1001ULL;
	DTO_FIELD_INFO(oilCardId) {
		info->description = ZH_WORDS_GETTER("namelist.field.oil_card_id");
	}

	// 油卡号（t_oil_card.oil_card_no）
	DTO_FIELD(String, oilCardNo) = "100023450001";
	DTO_FIELD_INFO(oilCardNo) {
		info->description = ZH_WORDS_GETTER("namelist.field.oil_card_no");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OIL_CARD_NAME_DTO_
