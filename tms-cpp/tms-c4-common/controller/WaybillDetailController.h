#pragma once
#ifndef _WAYBILL_DETAIL_CONTROLLER_H_
#define _WAYBILL_DETAIL_CONTROLLER_H_

#include "domain/query/WaybillDetailInfoQuery.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/WaybillDetailInfoVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tags")

class WaybillDetailController
    : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(WaybillDetailController);

public:
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("home.waybill_detail.query.summary"),
        queryWaybillDetail,
        WaybillDetailInfoQuery,
        WaybillDetailInfoJsonVO::Wrapper,
        API_TAG
    );

    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/waybill/query-one",
        queryWaybillDetail,
        WaybillDetailInfoQuery,
        executeQueryWaybillDetail(
            query,
            authObject->getPayload()
        )
    );

private:
    WaybillDetailInfoJsonVO::Wrapper executeQueryWaybillDetail(
        const WaybillDetailInfoQuery::Wrapper& query,
        const PayloadDTO& payload
    );
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILL_DETAIL_CONTROLLER_H_
