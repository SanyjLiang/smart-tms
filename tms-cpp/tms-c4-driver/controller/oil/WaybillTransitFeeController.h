#pragma once
#ifndef _WAYBILL_TRANSIT_FEE_CONTROLLER_H_
#define _WAYBILL_TRANSIT_FEE_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/WaybillTransitFeeDetailQuery.h"
#include "domain/vo/GetWaybillTransitFeeDetailVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybillTransitFee.tag")

class WaybillTransitFeeController
    : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(WaybillTransitFeeController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybillTransitFee.query.summary"),
        queryTransitFeeDetail,
        GetWaybillTransitFeeDetailJsonVO::Wrapper,
        API_TAG,
        API_DEF_ADD_PATH_PARAMS(
            Int64,
            "waybillId",
            ZH_WORDS_GETTER("waybillTransitFee.field.waybillId"),
            1,
            true
        );
    API_DEF_ADD_QUERY_PARAMS(
        String,
        "costType",
        ZH_WORDS_GETTER("waybillTransitFee.field.costType"),
        "OIL",
        false
    );
    API_DEF_ADD_QUERY_PARAMS(
        String,
        "startTime",
        ZH_WORDS_GETTER("waybillTransitFee.field.startTime"),
        "2026-01-01",
        false
    );
    API_DEF_ADD_QUERY_PARAMS(
        String,
        "endTime",
        ZH_WORDS_GETTER("waybillTransitFee.field.endTime"),
        "2026-12-31",
        false
    );
        )

        ENDPOINT(
            API_M_GET,
            "/waybill/{waybillId}/transit-cost",
            queryTransitFeeDetail,
            PATH(Int64, waybillId),
            QUERIES(QueryParams, queryParams),
            API_HANDLER_AUTH_PARAME
        )
    {
        API_HANDLER_QUERY_PARAM(
            query,
            WaybillTransitFeeDetailQuery,
            queryParams
        );

        query->waybillId = waybillId;

        API_HANDLER_RESP_VO(
            execQueryTransitFeeDetail(query)
        );
    }

private:
    GetWaybillTransitFeeDetailJsonVO::Wrapper execQueryTransitFeeDetail(
        const WaybillTransitFeeDetailQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILL_TRANSIT_FEE_CONTROLLER_H_