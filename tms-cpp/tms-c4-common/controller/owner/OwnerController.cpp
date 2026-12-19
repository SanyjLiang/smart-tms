/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#include "stdafx.h"
#include "OwnerController.h"
#include "service/owner/OwnerService.h"

OwnerNamePageJsonVO::Wrapper OwnerController::execQueryOwnerNamePage(
    const OwnerQuery::Wrapper& query)
{
    auto result = OwnerNamePageJsonVO::createShared();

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

    // The owner name page is provided by the service layer.
    try
    {
        result->success(OwnerService().listOwnerNamePage(query));
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("OwnerController", "Name query failed: %s", error.what());
        result->fail(nullptr);
    }
    return result;
}
