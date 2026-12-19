#include "stdafx.h"
#include "OrderController.h"
#include "service/order/OrderService.h"
#include "service/systemlog/SystemLogService.h"
#include <string>

namespace {
    inline ResultStatus paramInvalid(const std::string& msg)
    {
        return ResultStatus(msg, 9995);
    }
}

// 获取订单详情
OrderJsonVO::Wrapper OrderController::execQueryOne(const Int64& id, const PayloadDTO& payload)
{
    auto jvo = OrderJsonVO::createShared();
    if (!id || id.getValue(0) <= 0)
    {
        jvo->init(nullptr, paramInvalid(u8"订单ID不能为空且必须大于0"));
        return jvo;
    }

    bool succeeded = false;
    std::string failReason;
    auto data = OrderService().getById(id.getValue(0), payload);
    if (!data)
    {
        failReason = "订单不存在";
        jvo->init(nullptr, RS_PARAMS_INVALID);
    }
    else
    {
        succeeded = true;
        jvo->success(data);
    }

    SystemLogService().addOperateLog(payload, "订单", "获取订单详情",
        "/app/platform/order/query-one", "GET", std::to_string(id.getValue(0)), succeeded, failReason);
    return jvo;
}

// 获取订单列表
OrderPageJsonVO::Wrapper OrderController::execQueryAll(const OrderQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = OrderPageJsonVO::createShared();
    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }
    std::string errmsg = query->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, paramInvalid(errmsg));
        return jvo;
    }

    bool succeeded = false;
    std::string failReason;
    query->setPayload(&payload);
    auto pages = OrderService().listAll(query);
    if (!pages)
    {
        failReason = "查询订单列表失败";
        jvo->init(nullptr, RS_SERVER_ERROR);
    }
    else
    {
        succeeded = true;
        jvo->success(pages);
    }

    SystemLogService().addOperateLog(payload, "订单", "获取订单列表",
        "/app/platform/order/query-all", "GET", std::string(), succeeded, failReason);
    return jvo;
}

// 新增订单
OrderIdentityJsonVO::Wrapper OrderController::execAddOrder(const OrderAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto jvo = OrderIdentityJsonVO::createShared();
    if (!dto)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }
    std::string errmsg = dto->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, paramInvalid(errmsg));
        return jvo;
    }

    bool succeeded = false;
    std::string failReason;
    dto->setPayload(&payload);
    auto identity = OrderService().saveData(dto);
    if (!identity)
    {
        failReason = "新增订单失败";
        jvo->init(nullptr, RS_SERVER_ERROR);
    }
    else
    {
        succeeded = true;
        jvo->success(identity);
    }

    // 操作日志：所有接口访问都会生成记录
    SystemLogService().addOperateLog(payload, "订单", "新增订单",
        "/app/platform/order/add-order", "POST", std::string(), succeeded, failReason);
    // 单据日志：仅订单/运单相关接口调用，业务类型 7 = 订单，操作类型 1 = 保存
    if (succeeded)
    {
        SystemLogService().addDataTracerLog(payload, 7, identity->orderId.getValue(0), 1, "新增订单");
    }
    return jvo;
}