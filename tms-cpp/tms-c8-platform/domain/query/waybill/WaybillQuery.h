#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouyiyekaixin
 @Date: 2026/11/19 10:00:00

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
#ifndef _WAYBILL_QUERY_
#define _WAYBILL_QUERY_

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query model for the waybill data selection page.
 */
class WaybillQuery : public PageQuery
{
    DTO_INIT(WaybillQuery, PageQuery);

    API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("waybill.field.keywords"));
    API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
    API_DTO_FIELD_DEFAULT(UInt64, orderId, ZH_WORDS_GETTER("waybill.field.orderId"));
    API_DTO_FIELD_DEFAULT(UInt64, shipperId, ZH_WORDS_GETTER("waybill.field.shipperId"));
    API_DTO_FIELD_DEFAULT(UInt64, driverId, ZH_WORDS_GETTER("waybill.field.driverId"));
    API_DTO_FIELD_DEFAULT(UInt64, vehicleId, ZH_WORDS_GETTER("waybill.field.vehicleId"));
    API_DTO_FIELD_DEFAULT(UInt64, fleetId, ZH_WORDS_GETTER("waybill.field.fleetId"));
    API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
    API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("waybill.field.auditStatus"));
    API_DTO_FIELD_DEFAULT(Int32, payStatus, ZH_WORDS_GETTER("waybill.field.payStatus"));
    API_DTO_FIELD_DEFAULT(Int32, settleType, ZH_WORDS_GETTER("waybill.field.settleType"));
    API_DTO_FIELD_DEFAULT(Int32, settleMode, ZH_WORDS_GETTER("waybill.field.settleMode"));
    API_DTO_FIELD_DEFAULT(String, startTime, ZH_WORDS_GETTER("waybill.field.startTime"));
    API_DTO_FIELD_DEFAULT(String, endTime, ZH_WORDS_GETTER("waybill.field.endTime"));

public:
    WaybillQuery()
    {
        pageIndex = 1;
        pageSize = 10;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_QUERY_
