/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "WaybillDetailController.h"

#include "service/waybill/WaybillDetailService.h"
#include <stdexcept>

WaybillDetailJsonVO::Wrapper WaybillDetailController::execQueryWaybillDetail(
    const WaybillDetailQuery::Wrapper& query, int64_t enterpriseId)
{
    auto result = WaybillDetailJsonVO::createShared();
    try
    {
        WaybillDetailService service;
        result->success(service.queryDetail(query, enterpriseId));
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
