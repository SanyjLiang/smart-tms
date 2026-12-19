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
#ifndef _WAYBILL_CONTROLLER_H_
#define _WAYBILL_CONTROLLER_H_

#include "domain/query/waybill/WaybillQuery.h"
#include "domain/vo/waybill/WaybillVO.h"
#include "domain/vo/waybill/WaybillCostVO.h"
#include "domain/dto/waybill/WaybillCostUpdateDTO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class WaybillController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(WaybillController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.query.summary"),
        queryWaybills,
        WaybillPageJsonVO::Wrapper,
        API_TAG,
        API_DEF_ADD_QUERY_PARAMS(
            UInt64,
            "pageIndex",
            API_PAGE_INDEX_DESC,
            1,
            true);
        API_DEF_ADD_QUERY_PARAMS(
            UInt64,
            "pageSize",
            API_PAGE_SIZE_DESC,
            10,
            true);
        API_DEF_ADD_QUERY_PARAMS(
            String,
            "keywords",
            ZH_WORDS_GETTER("waybill.field.keywords"),
            "YD202611190001",
            false);
        API_DEF_ADD_QUERY_PARAMS(
            String,
            "waybillNumber",
            ZH_WORDS_GETTER("waybill.field.waybillNumber"),
            "YD202611190001",
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int64,
            "orderId",
            ZH_WORDS_GETTER("waybill.field.orderId"),
            20001,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int64,
            "shipperId",
            ZH_WORDS_GETTER("waybill.field.shipperId"),
            30001,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int64,
            "driverId",
            ZH_WORDS_GETTER("waybill.field.driverId"),
            40001,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int64,
            "vehicleId",
            ZH_WORDS_GETTER("waybill.field.vehicleId"),
            50001,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int64,
            "fleetId",
            ZH_WORDS_GETTER("waybill.field.fleetId"),
            60001,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int32,
            "waybillStatus",
            ZH_WORDS_GETTER("waybill.field.waybillStatus"),
            20,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int32,
            "auditStatus",
            ZH_WORDS_GETTER("waybill.field.auditStatus"),
            1,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int32,
            "payStatus",
            ZH_WORDS_GETTER("waybill.field.payStatus"),
            0,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int32,
            "settleType",
            ZH_WORDS_GETTER("waybill.field.settleType"),
            10,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            Int32,
            "settleMode",
            ZH_WORDS_GETTER("waybill.field.settleMode"),
            10,
            false);
        API_DEF_ADD_QUERY_PARAMS(
            String,
            "startTime",
            ZH_WORDS_GETTER("waybill.field.startTime"),
            "2026-11-01",
            false);
        API_DEF_ADD_QUERY_PARAMS(
            String,
            "endTime",
            ZH_WORDS_GETTER("waybill.field.endTime"),
            "2026-11-19",
            false);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/platform/waybill/query-all",
        queryWaybills,
        WaybillQuery,
        execQueryWaybills(query, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.query-cost.summary"),
        queryWaybillCosts,
        WaybillCostSummaryJsonVO::Wrapper,
        API_TAG,
        API_DEF_ADD_QUERY_PARAMS(
            UInt64,
            "waybillId",
            ZH_WORDS_GETTER("waybill.field.waybillId"),
            1900000000000000001,
            true);
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_GET,
        "/app/platform/waybill/query-cost",
        queryWaybillCosts,
        QUERY(UInt64, waybillId),
        execQueryWaybillCosts(waybillId, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.modify-cost.summary"),
        modifyWaybillCosts,
        WaybillCostResultJsonVO::Wrapper,
        API_TAG);
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST,
        "/app/platform/waybill/modify-cost",
        modifyWaybillCosts,
        BODY_DTO(WaybillCostUpdateDTO::Wrapper, dto),
        execModifyWaybillCosts(dto, authObject->getPayload()));

private:
    WaybillPageJsonVO::Wrapper execQueryWaybills(const WaybillQuery::Wrapper& query,
        const PayloadDTO& payload);
    WaybillCostSummaryJsonVO::Wrapper execQueryWaybillCosts(const UInt64& waybillId,
        const PayloadDTO& payload);
    WaybillCostResultJsonVO::Wrapper execModifyWaybillCosts(
        const WaybillCostUpdateDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILL_CONTROLLER_H_
