#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/23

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
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillCargoDTO : public oatpp::DTO
{
    DTO_INIT(WaybillCargoDTO, DTO);

    API_DTO_FIELD_REQUIRE(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybill-id"), true);
    API_DTO_FIELD_REQUIRE(Int32, type, ZH_WORDS_GETTER("waybill.field.load-unload-type"), true);
    API_DTO_FIELD_REQUIRE(String, operateTime, ZH_WORDS_GETTER("waybill.cargo-write.operate-time"), true);
    API_DTO_FIELD_REQUIRE(String, location, ZH_WORDS_GETTER("waybill.field.location"), false);
    API_DTO_FIELD_REQUIRE(String, longitude, ZH_WORDS_GETTER("waybill.field.longitude"), false);
    API_DTO_FIELD_REQUIRE(String, latitude, ZH_WORDS_GETTER("waybill.field.latitude"), false);
    API_DTO_FIELD_REQUIRE(String, attachment, ZH_WORDS_GETTER("waybill.field.attachment"), true);
    API_DTO_FIELD_REQUIRE(String, sceneAttachment, ZH_WORDS_GETTER("waybill.cargo-write.scene-attachment"), false);
    API_DTO_FIELD_REQUIRE(String, poundListAttachment, ZH_WORDS_GETTER("waybill.cargo-write.pound-list-attachment"), false);
    API_DTO_FIELD_REQUIRE(Float64, poundWeight, ZH_WORDS_GETTER("waybill.field.pound-weight"), false);
};

class WaybillCargoEditDTO : public WaybillCargoDTO
{
    DTO_INIT(WaybillCargoEditDTO, WaybillCargoDTO);

    API_DTO_FIELD_REQUIRE(Int64, voucherId, ZH_WORDS_GETTER("waybill.field.voucher-id"), true);
};

class WaybillSealEditDTO : public oatpp::DTO
{
    DTO_INIT(WaybillSealEditDTO, DTO);

    API_DTO_FIELD_REQUIRE(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybill-id"), true);
    API_DTO_FIELD_REQUIRE(String, leadSealNumber, ZH_WORDS_GETTER("waybill.cargo-write.lead-seal-number"), true);
    API_DTO_FIELD_REQUIRE(String, previousLeadSealNumber, ZH_WORDS_GETTER("waybill.field.previous-lead-seal-number"), false);
};

#include OATPP_CODEGEN_END(DTO)
