#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_DETAIL_CONTROLLER_H
#define WAYBILL_DETAIL_CONTROLLER_H

#include "domain/query/waybill/WaybillDetailQuery.h"
#include "domain/vo/waybill/WaybillDetailVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class WaybillDetailController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(WaybillDetailController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.query-one.summary"), queryWaybillDetail,
        WaybillDetailJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(WaybillDetailQuery););

    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET, "/app/common/waybill/query-one", queryWaybillDetail,
        WaybillDetailQuery, execQueryWaybillDetail(query, authObject->getPayload().getEnterpriseId()));

private:
    static WaybillDetailJsonVO::Wrapper execQueryWaybillDetail(
        const WaybillDetailQuery::Wrapper& query, int64_t enterpriseId);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // WAYBILL_DETAIL_CONTROLLER_H
