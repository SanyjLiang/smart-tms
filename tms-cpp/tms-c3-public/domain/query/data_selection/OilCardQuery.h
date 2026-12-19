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
#ifndef _OIL_CARD_QUERY_
#define _OIL_CARD_QUERY_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 油卡名称列表只有一个条件：司机是谁。
// 一个司机也就一两张卡，所以不分页，没有继承 PageQuery。
class OilCardQuery : public oatpp::DTO
{
	DTO_INIT(OilCardQuery, DTO);
	// 司机ID，必填，对应 t_oil_card.use_driver_id（持卡人）。默认 0 表示没传，会被参数校验挡掉
	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("oil-card.field.driverId");
	}
	// 企业ID，可选；不传时取 Token 里的企业，显式传 0 表示不限企业
	DTO_FIELD(UInt64, enterpriseId);
	DTO_FIELD_INFO(enterpriseId) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("oil-card.field.enterpriseId");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_OIL_CARD_QUERY_
