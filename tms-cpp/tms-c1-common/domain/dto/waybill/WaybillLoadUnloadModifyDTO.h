#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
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
#ifndef _WAYBILLLOADUNLOADMODITY_DTO_
#define _WAYBILLLOADUNLOADMODITY_DTO_
#include "../../GlobalInclude.h"
#include "WaybillLoadUnloadValidation.h"
#include <charconv>
#include <cstdint>
#include <system_error>
#include "WaybillLoadUnloadAddDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 修改装卸货时接收的请求数据
 */
class WaybillLoadUnloadModifyDTO : public WaybillLoadUnloadAddDTO
{
    DTO_INIT(WaybillLoadUnloadModifyDTO, WaybillLoadUnloadAddDTO);

    API_DTO_FIELD_REQUIRE(oatpp::Int64, voucherId,
        ZH_WORDS_GETTER("waybill.field.waybillVoucherId"), true);

public:
    std::string validate() const
    {
        const auto error = WaybillLoadUnloadAddDTO::validate();
        if (!error.empty()) {
            return error;
        }

        if (!voucherId) {
            return ZH_WORDS_GETTER("waybill.validation.voucher-id-required");
        }
        if (*voucherId <= 0) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-voucher-id");
        }

        return {};
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILLLOADUNLOADMODITY_DTO_