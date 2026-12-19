#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/26 23:47:08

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
#ifndef WAYBILL_DETAIL_DTO_H
#define WAYBILL_DETAIL_DTO_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Public waybill details.
class WaybillDetailDTO : public oatpp::DTO
{
    DTO_INIT(WaybillDetailDTO, DTO);
    API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
    API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
    API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
    API_DTO_FIELD_DEFAULT(String, routeName, ZH_WORDS_GETTER("waybill.field.routeName"));
    API_DTO_FIELD_DEFAULT(String, leadSealNumber, ZH_WORDS_GETTER("waybill.field.leadSealNumber"));
    API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("waybill.field.driverName"));
    API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("waybill.field.vehicleNumber"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !WAYBILL_DETAIL_DTO_H
