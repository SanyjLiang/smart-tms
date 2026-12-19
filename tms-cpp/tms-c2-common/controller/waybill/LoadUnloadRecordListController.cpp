/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "LoadUnloadRecordListController.h"

#include "service/waybill/LoadUnloadService.h"
#include <stdexcept>

LoadUnloadRecordListJsonVO::Wrapper
LoadUnloadRecordListController::execQueryLoadUnloadRecordList(
    const LoadUnloadRecordListQuery::Wrapper& query, int64_t enterpriseId)
{
    auto result = LoadUnloadRecordListJsonVO::createShared();
    try
    {
        LoadUnloadService service;
        result->success(service.queryRecordList(query, enterpriseId));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}
