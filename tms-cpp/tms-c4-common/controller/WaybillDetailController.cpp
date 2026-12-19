#include "stdafx.h"
#include "WaybillDetailController.h"
#include "service/shiyue/WaybillDetailService.h"

WaybillDetailInfoJsonVO::Wrapper
WaybillDetailController::executeQueryWaybillDetail(
    const WaybillDetailInfoQuery::Wrapper& query,
    const PayloadDTO& payload)
{
    (void)payload;

    auto vo = WaybillDetailInfoJsonVO::createShared();
    if (!query)
    {
        vo->init(nullptr, RS_PARAMS_INVALID);
        return vo;
    }

    std::string error = query->validate();
    if (!error.empty())
    {
        vo->init(nullptr, RS_PARAMS_INVALID);
        return vo;
    }

    auto data = WaybillDetailService().getByWaybillId(
        query->waybillId.getValue(0)
    );
    if (!data)
    {
        vo->init(nullptr, RS_FAIL);
        return vo;
    }

    vo->success(data);
    return vo;
}
