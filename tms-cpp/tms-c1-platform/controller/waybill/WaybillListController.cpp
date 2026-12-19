#include "stdafx.h"
#include "WaybillListController.h"
#include "service/waybill/WaybillService.h"
#include "service/systemlog/SystemLogService.h"

#include <string>

// Query the waybill list with conditions and pagination
WaybillPageJsonVO::Wrapper WaybillListController::executeQueryAll(
    const WaybillListQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = WaybillPageJsonVO::createShared();
    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }
    // The validation rules are defined in the query object
    const std::string errmsg = query->validate();
    if (!errmsg.empty())
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }
    // Without a login identity there is no enterprise scope,
    // reject the request instead of returning data of another tenant
    if (payload.getId().empty())
    {
        jvo->init(nullptr, RS_UNAUTHORIZED);
        return jvo;
    }

    // Report the operate log, a failure of the log never breaks the business
    SystemLogService().addOperateLog(payload, ZH_WORDS_GETTER("waybill.tag"),
        ZH_WORDS_GETTER("waybill.query-all.summary"),
        "/app/platform/waybill/query-all", "GET", std::string(), true, std::string());

    jvo->success(WaybillService().listAll(query, payload.getEnterpriseId()));
    return jvo;
}