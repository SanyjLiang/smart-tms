#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/18 16:17:41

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
#ifndef _WAYBILLSEAL_DTO_
#define _WAYBILLSEAL_DTO_
#include "../../GlobalInclude.h"
#include "WaybillLoadUnloadValidation.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 修改铅封号时接收的请求数据
 */
class WaybillSealDTO : public oatpp::DTO
{
    DTO_INIT(WaybillSealDTO, DTO);

    API_DTO_FIELD_REQUIRE(oatpp::UInt64, waybillId,
        ZH_WORDS_GETTER("waybill.field.waybillId"), true);

    API_DTO_FIELD_REQUIRE(String, leadSealNumber,
        ZH_WORDS_GETTER("waybill.field.leadSealNumber"), true);

    API_DTO_FIELD_DEFAULT(String, previousLeadSealNumber,
        ZH_WORDS_GETTER("waybill.field.previousLeadSealNumber"));

public:
    std::string validate() const
    {
        if (!waybillValidation::isSupportedWaybillId(waybillId)) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-waybill-id");
        }

        if (!waybillValidation::hasText(leadSealNumber)) {
            return ZH_WORDS_GETTER("waybill.validation.lead-seal-number-required");
        }

        if (leadSealNumber->size() > 1000) {
            return ZH_WORDS_GETTER("waybill.validation.lead-seal-number-too-long");
        }

        return {};
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILLSEAL_DTO_