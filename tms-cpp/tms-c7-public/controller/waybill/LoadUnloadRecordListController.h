#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: yeyushengfan
 @Date: 2026/11/20
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_RECORD_LIST_CONTROLLER_H
#define WAYBILL_LOAD_UNLOAD_RECORD_LIST_CONTROLLER_H

#include "domain/query/waybill/LoadUnloadRecordListQuery.h"
#include "domain/vo/waybill/LoadUnloadRecordListVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class LoadUnloadRecordListController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(LoadUnloadRecordListController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.load-unload-record-list.summary"),
        queryLoadUnloadRecordList, LoadUnloadRecordListJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(LoadUnloadRecordListQuery);
        info->responses.at(Status::CODE_200).addExample(
            "success", execQueryLoadUnloadRecordList(
                LoadUnloadRecordListQuery::createShared())););

    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET, "/app/common/waybill/query-load-unload-all",
        queryLoadUnloadRecordList, LoadUnloadRecordListQuery,
        execQueryLoadUnloadRecordList(query));

private:
    static LoadUnloadRecordListJsonVO::Wrapper execQueryLoadUnloadRecordList(
        const LoadUnloadRecordListQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // WAYBILL_LOAD_UNLOAD_RECORD_LIST_CONTROLLER_H
