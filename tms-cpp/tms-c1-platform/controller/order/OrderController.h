#pragma once
#ifndef _ORDERCONTROLLER_H_
#define _ORDERCONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/order/OrderQuery.h"
#include "domain/vo/order/OrderVO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("order.tag")

class OrderController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(OrderController);
public:
    // Query the order detail
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.query-one.summary"), queryOne, OrderJsonVO::Wrapper, API_TAG,
        API_DEF_ADD_QUERY_PARAMS(Int64, "orderId", ZH_WORDS_GETTER("order.field.orderId"), 1L, true);
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/platform/order/query-one",
        queryOne, QUERY(Int64, orderId), execQueryOne(orderId, authObject->getPayload()));

    // Query the order list with conditions and pagination
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("order.query-all.summary"),
        queryAll, OrderQuery, OrderPageJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/order/query-all",
        queryAll, OrderQuery, execQueryAll(query, authObject->getPayload()));

    // Add an order
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.add-order.summary"),
        addOrder, OrderIdentityJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/order/add-order",
        addOrder, BODY_DTO(OrderAddDTO::Wrapper, dto), execAddOrder(dto, authObject->getPayload()));

private:
    OrderJsonVO::Wrapper execQueryOne(const Int64& id, const PayloadDTO& payload);
    OrderPageJsonVO::Wrapper execQueryAll(const OrderQuery::Wrapper& query, const PayloadDTO& payload);
    OrderIdentityJsonVO::Wrapper execAddOrder(const OrderAddDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_ORDERCONTROLLER_H_
