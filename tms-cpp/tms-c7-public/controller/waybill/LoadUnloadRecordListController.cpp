#include "stdafx.h"
#include "LoadUnloadRecordListController.h"
#include "service/waybill/WaybillService.h"

LoadUnloadRecordListJsonVO::Wrapper
LoadUnloadRecordListController::execQueryLoadUnloadRecordList(
    const LoadUnloadRecordListQuery::Wrapper& query)
{
    auto result = LoadUnloadRecordListJsonVO::createShared();

    std::string errmsg = query->validate();
    if (errmsg != "")
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = errmsg.c_str();
        return result;
    }

    WaybillService service;
    result->success(service.queryLoadUnloadRecordList(query));
    return result;
}
