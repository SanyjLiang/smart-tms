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
#ifndef _WAYBILLLOADUNLOADADD_VO_
#define _WAYBILLLOADUNLOADADD_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


class WaybillLoadUnloadVO : public oatpp::DTO
{
    DTO_INIT(WaybillLoadUnloadVO, DTO);

    API_DTO_FIELD_DEFAULT(oatpp::UInt64, voucherId,
        ZH_WORDS_GETTER("waybill.field.waybillVoucherId"));

    API_DTO_FIELD_DEFAULT(oatpp::UInt64, waybillId,
        ZH_WORDS_GETTER("waybill.field.waybillId"));

    API_DTO_FIELD_DEFAULT(Int32, type,
        ZH_WORDS_GETTER("waybill.field.type"));

    API_DTO_FIELD_DEFAULT(String, location,
        ZH_WORDS_GETTER("waybill.field.location"));

    API_DTO_FIELD_DEFAULT(String, longitude,
        ZH_WORDS_GETTER("waybill.field.longitude"));

    API_DTO_FIELD_DEFAULT(String, latitude,
        ZH_WORDS_GETTER("waybill.field.latitude"));

    API_DTO_FIELD_DEFAULT(String, attachment,
        ZH_WORDS_GETTER("waybill.field.attachment"));

    API_DTO_FIELD_DEFAULT(String, sceneAttachment,
        ZH_WORDS_GETTER("waybill.field.sceneAttachment"));

    API_DTO_FIELD_DEFAULT(String, poundListAttachment,
        ZH_WORDS_GETTER("waybill.field.poundListAttachment"));

    API_DTO_FIELD_DEFAULT(oatpp::Float64, poundWeight,
        ZH_WORDS_GETTER("waybill.field.weight"));

    API_DTO_FIELD_DEFAULT(String, operateTime,
        ZH_WORDS_GETTER("waybill.field.createTime"));
};

class WaybillLoadUnloadJsonVO : public JsonVO<WaybillLoadUnloadVO::Wrapper>
{
    DTO_INIT(WaybillLoadUnloadJsonVO, JsonVO<WaybillLoadUnloadVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILLLOADUNLOADADD_VO_