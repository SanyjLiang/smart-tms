#include "stdafx.h"
#include "LoadUnloadDetailController.h"
#include "service/waybill/WaybillService.h"

LoadUnloadDetailJsonVO::Wrapper LoadUnloadDetailController::execQueryLoadUnloadDetail(
    const LoadUnloadDetailQuery::Wrapper& query)
{
    auto result = LoadUnloadDetailJsonVO::createShared();

    std::string errmsg = query->validate();
    if (errmsg != "")
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = errmsg.c_str();
        return result;
    }

    WaybillService service;
    auto data = service.queryLoadUnloadDetail(query);
    if (!data)
    {
        result->init(nullptr, RS_FAIL);
        result->message = "voucher not found";
        return result;
    }

    result->success(data);
    return result;
}
