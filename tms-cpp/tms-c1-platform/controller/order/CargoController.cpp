#include "stdafx.h"
#include "CargoController.h"
#include "service/order/CargoService.h"
#include "service/systemlog/SystemLogService.h"

// 获取业务类型名称列表
BusinessTypesJsonVO::Wrapper CargoController::executeQueryBizTypeList(const BussinessTypeQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = BusinessTypesJsonVO::createShared();

    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        SystemLogService().addOperateLog(payload, u8"订单", u8"获取业务类型名称列表",
            "/app/platform/order/query-business-types", "GET", std::string(), false, u8"查询对象为空");
        return jvo;
    }

    auto result = CargoService().listBizType(query);

    jvo->success(result);

    SystemLogService().addOperateLog(payload, u8"订单", u8"获取业务类型名称列表",
        "/app/platform/order/query-business-types", "GET", std::string(), true, std::string());
    return jvo;
}

// 获取柜型名称列表
CabinetTypesJsonVO::Wrapper CargoController::executeQueryCabinetList(const CabinetQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = CabinetTypesJsonVO::createShared();

    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        SystemLogService().addOperateLog(payload, u8"订单", u8"获取柜型名称列表",
            "/app/platform/order/query-cabinet-types", "GET", std::string(), false, u8"查询对象为空");
        return jvo;
    }

    auto result = CargoService().listCabinet(query);

    jvo->success(result);

    SystemLogService().addOperateLog(payload, u8"订单", u8"获取柜型名称列表",
        "/app/platform/order/query-cabinet-types", "GET", std::string(), true, std::string());
    return jvo;
}

// 获取货物名称列表（条件与分页）
GoodsPageJsonVO::Wrapper CargoController::executeQueryAllGoods(const GoodsQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = GoodsPageJsonVO::createShared();

    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        SystemLogService().addOperateLog(payload, u8"订单", u8"获取货物名称列表",
            "/app/platform/order/query-goods", "GET", std::string(), false, u8"查询对象为空");
        return jvo;
    }

    std::string errmsg = query->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, ResultStatus(errmsg, 9995));
        SystemLogService().addOperateLog(payload, u8"订单", u8"获取货物名称列表",
            "/app/platform/order/query-goods", "GET", std::string(), false, errmsg);
        return jvo;
    }

    // 分页参数归一化：页码从 1 开始，条数 1 至 100
    UInt64 pageIndex = 1;
    UInt64 pageSize = 10;
    if (query->pageIndex) pageIndex = query->pageIndex.getValue(1);
    if (query->pageSize) pageSize = query->pageSize.getValue(10);
    if (pageIndex < 1) pageIndex = 1;
    if (pageSize < 1) pageSize = 10;
    if (pageSize > 100) pageSize = 100;
    query->pageIndex = pageIndex;
    query->pageSize = pageSize;

    std::string param = "pageIndex=" + std::to_string(pageIndex) + ";pageSize=" + std::to_string(pageSize) + ";";
    if (query->goodsKeyword)
    {
        param += "goodsKeyword=" + query->goodsKeyword.getValue("") + ";";
    }

    auto page = CargoService().pageGoods(query);

    jvo->success(page);

    SystemLogService().addOperateLog(payload, u8"订单", u8"获取货物名称列表",
        "/app/platform/order/query-goods", "GET", param, true, std::string());
    return jvo;
}