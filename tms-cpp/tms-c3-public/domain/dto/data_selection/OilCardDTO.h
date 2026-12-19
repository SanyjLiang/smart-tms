/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/29 20:20:00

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
#ifndef _OIL_CARD_DTO_
#define _OIL_CARD_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 司机油卡下拉的一项，下拉里显示「油卡号(专卡)」，字段名跟 t_oil_card 对齐
class OilCardNameDTO : public oatpp::DTO
{
	DTO_INIT(OilCardNameDTO, DTO);
	// t_oil_card.oil_card_id，选项值
	DTO_FIELD(UInt64, oilCardId);
	DTO_FIELD_INFO(oilCardId) {
		info->description = ZH_WORDS_GETTER("oil-card.field.oilCardId");
	}
	// t_oil_card.oil_card_no，下拉里显示的那串卡号
	DTO_FIELD(String, oilCardNo) = ZH_WORDS_GETTER("oil-card.example.firstOilCardNo");
	DTO_FIELD_INFO(oilCardNo) {
		info->description = ZH_WORDS_GETTER("oil-card.field.oilCardNo");
	}};

#include OATPP_CODEGEN_END(DTO)
#endif // !_OIL_CARD_DTO_
