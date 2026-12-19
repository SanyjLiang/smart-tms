#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: yeyushengfan
 @Date: 2026/11/20
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_DETAIL_CONTROLLER_H
#define WAYBILL_DETAIL_CONTROLLER_H

#include "domain/query/waybill/WaybillDetailQuery.h"
#include "domain/vo/waybill/WaybillDetailVO.h"
using namespace oatpp;

#include "service/waybill/WaybillService.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class WaybillDetailController : public oatpp::web::server::api::ApiController
{
public:
    explicit WaybillDetailController(std::shared_ptr<ObjectMapper> objectMapper,
        std::shared_ptr<WaybillApiService> service = std::make_shared<WaybillService>())
        : ApiController(objectMapper), service(std::move(service))
    {
        setDefaultAuthorizationHandler(std::make_shared<CustomerAuthorizeHandler>());
    }

    static std::shared_ptr<WaybillDetailController> createShared(
        OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper),
        std::shared_ptr<WaybillApiService> service = std::make_shared<WaybillService>())
    {
        return std::make_shared<WaybillDetailController>(objectMapper, std::move(service));
    }

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.detail.summary"), queryWaybillDetail,
        WaybillDetailJsonVO::Wrapper, API_TAG,
        API_DEF_ADD_QUERY_PARAMS(Int64, "waybillId", ZH_WORDS_GETTER("waybill.field.waybill-id"), 10001, true);
        addExamples(info);
    );

    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/waybill/query-one", queryWaybillDetail,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        execQueryWaybillDetail(request->getQueryParameters(), authObject->getPayload()));

private:
    const std::shared_ptr<WaybillApiService> service;

    static void addExamples(const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info);
    WaybillDetailJsonVO::Wrapper execQueryWaybillDetail(const QueryParams& params,
        const PayloadDTO& actor);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // WAYBILL_DETAIL_CONTROLLER_H
