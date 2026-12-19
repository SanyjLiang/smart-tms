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
#ifndef _OIL_CARD_VO_
#define _OIL_CARD_VO_
#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/data_selection/OilCardDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 油卡名称列表的响应，一个司机就几张卡，data 直接是数组，不包分页
class OilCardNameListJsonVO : public ListJsonVO<OilCardNameDTO::Wrapper>
{
	DTO_INIT(OilCardNameListJsonVO, ListJsonVO<OilCardNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_OIL_CARD_VO_
