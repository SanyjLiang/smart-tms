#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: yeyushengfan
 @Date: 2026/11/20
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_DETAIL_CONTROLLER_H
#define WAYBILL_LOAD_UNLOAD_DETAIL_CONTROLLER_H

#include "domain/query/waybill/LoadUnloadDetailQuery.h"
#include "domain/vo/waybill/LoadUnloadDetailVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class LoadUnloadDetailController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(LoadUnloadDetailController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.load-unload-detail.summary"),
        queryLoadUnloadDetail, LoadUnloadDetailJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(LoadUnloadDetailQuery);
        info->responses.at(Status::CODE_200).addExample(
            "success", execQueryLoadUnloadDetail(LoadUnloadDetailQuery::createShared())););

    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET, "/app/common/waybill/query-load-unload-one", queryLoadUnloadDetail,
        LoadUnloadDetailQuery, execQueryLoadUnloadDetail(query));

private:
    static LoadUnloadDetailJsonVO::Wrapper execQueryLoadUnloadDetail(
        const LoadUnloadDetailQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // WAYBILL_LOAD_UNLOAD_DETAIL_CONTROLLER_H
