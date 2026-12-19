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
#ifndef _WAYBILLLOADUNLOADADD_DTO_
#define _WAYBILLLOADUNLOADADD_DTO_
#include "../../GlobalInclude.h"
#include "WaybillLoadUnloadValidation.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 新增装卸货时接收的请求数据
 */
class WaybillLoadUnloadAddDTO : public oatpp::DTO
{
    DTO_INIT(WaybillLoadUnloadAddDTO, DTO);

    API_DTO_FIELD_REQUIRE(oatpp::UInt64, waybillId,
        ZH_WORDS_GETTER("waybill.field.waybillId"), true);

    API_DTO_FIELD_REQUIRE(Int32, type,
        ZH_WORDS_GETTER("waybill.field.type"), true);

    API_DTO_FIELD_REQUIRE(String, attachment,
        ZH_WORDS_GETTER("waybill.field.attachment"), true);

    API_DTO_FIELD_DEFAULT(String, sceneAttachment,
        ZH_WORDS_GETTER("waybill.field.sceneAttachment"));

    API_DTO_FIELD_DEFAULT(String, poundListAttachment,
        ZH_WORDS_GETTER("waybill.field.poundListAttachment"));

    API_DTO_FIELD_DEFAULT(String, location,
        ZH_WORDS_GETTER("waybill.field.location"));

    API_DTO_FIELD_DEFAULT(String, longitude,
        ZH_WORDS_GETTER("waybill.field.longitude"));

    API_DTO_FIELD_DEFAULT(String, latitude,
        ZH_WORDS_GETTER("waybill.field.latitude"));

    API_DTO_FIELD_DEFAULT(oatpp::Float64, poundWeight,
        ZH_WORDS_GETTER("waybill.field.weight"));

    API_DTO_FIELD_REQUIRE(String, operateTime,
        ZH_WORDS_GETTER("waybill.field.createTime"), true);

public:
    std::string validate() const
    {
        if (!waybillValidation::isSupportedWaybillId(waybillId)) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-waybill-id");
        }

        if (!type) {
            return ZH_WORDS_GETTER("waybill.validation.load-type-required");
        }

        const int loadUnloadType = *type;
        if (loadUnloadType != 1 && loadUnloadType != 2 &&
            loadUnloadType != 101 && loadUnloadType != 102) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-load-type");
        }

        return {};
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILLLOADUNLOADADD_DTO_
