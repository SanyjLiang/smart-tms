#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
 @Date: 2026/11/21 00:15:00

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
#ifndef _WAYBILL_VOUCHER_VO_
#define _WAYBILL_VOUCHER_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/waybill/WaybillVoucherDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response body of "get one loading/unloading record".
 */
class WaybillVoucherJsonVO : public JsonVO<WaybillVoucherDTO::Wrapper>
{
	DTO_INIT(WaybillVoucherJsonVO, JsonVO<WaybillVoucherDTO::Wrapper>);
};

/**
 * Response body of "get the loading/unloading record list".
 */
class WaybillVoucherPageJsonVO : public JsonVO<WaybillVoucherPageDTO::Wrapper>
{
	DTO_INIT(WaybillVoucherPageJsonVO, JsonVO<WaybillVoucherPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_VOUCHER_VO_
