#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/02/20 16:29:31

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
#ifndef WAYBILL_DETAIL_VO_H
#define WAYBILL_DETAIL_VO_H

#include "domain/GlobalInclude.h"
#include "domain/dto/common/waybill/WaybillDetailDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 移动端运单详情响应视图对象
 */
class WaybillDetailJsonVO : public JsonVO<WaybillDetailDTO::Wrapper>
{
	DTO_INIT(WaybillDetailJsonVO, JsonVO<WaybillDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !WAYBILL_DETAIL_VO_H
