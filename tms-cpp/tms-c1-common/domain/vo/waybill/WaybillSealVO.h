#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/27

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
#ifndef _WAYBILLSEAL_VO_
#define _WAYBILLSEAL_VO_
#include "../../GlobalInclude.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillSealVO : public oatpp::DTO
{
    DTO_INIT(WaybillSealVO, DTO);

    API_DTO_FIELD(oatpp::UInt64, waybillId,
        ZH_WORDS_GETTER("waybill.field.waybillId"), false, 10001);

    API_DTO_FIELD(String, leadSealNumber,
        ZH_WORDS_GETTER("waybill.field.leadSealNumber"), false, "");

    API_DTO_FIELD(String, updateTime,
        ZH_WORDS_GETTER("waybill.field.updateTime"), false, "");
};

class WaybillSealJsonVO : public JsonVO<WaybillSealVO::Wrapper>
{
    DTO_INIT(WaybillSealJsonVO, JsonVO<WaybillSealVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILLSEAL_VO_