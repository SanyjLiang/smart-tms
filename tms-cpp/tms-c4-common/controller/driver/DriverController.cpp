/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#include "stdafx.h"
#include "DriverController.h"
#include "service/driver/DriverService.h"

DriverNamePageJsonVO::Wrapper DriverController::execQueryDriverNamePage(
    const DriverQuery::Wrapper& query)
{
    auto result = DriverNamePageJsonVO::createShared();

    if (!query)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }

    std::string errmsg = query->validate();
    if (!errmsg.empty())
    {
        result->init(nullptr, ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
        return result;
    }

    // The driver name page is provided by the service layer.
    try
    {
        result->success(DriverService().listDriverNamePage(query));
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("DriverController", "Name query failed: %s", error.what());
        result->fail(nullptr);
    }
    return result;
}
