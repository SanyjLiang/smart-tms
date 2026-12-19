#include "stdafx.h"
#include "WaybillTransitFeeController.h"

#include "service/waybillcost/WaybillTransitFeeService.h"

GetWaybillTransitFeeDetailJsonVO::Wrapper
WaybillTransitFeeController::execQueryTransitFeeDetail(
    const WaybillTransitFeeDetailQuery::Wrapper& query)
{
    auto vo = GetWaybillTransitFeeDetailJsonVO::createShared();

    if (!query)
    {
        vo->setStatus(RS_PARAMS_INVALID);
        vo->message = "查询条件不能为空";
        return vo;
    }

    auto error = query->validate();

    if (!error.empty())
    {
        vo->setStatus(RS_PARAMS_INVALID);
        vo->message = error;
        return vo;
    }

    WaybillTransitFeeService service;
    auto data = service.getDetail(query);

    if (!data)
    {
        vo->setStatus(RS_FAIL);
        vo->message = "查询在途费用失败";
        return vo;
    }

    vo->success(data);
    return vo;
}