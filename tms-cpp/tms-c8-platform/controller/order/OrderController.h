#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/

#include "domain/query/order/OrderDetailQuery.h"
#include "domain/vo/order/OrderVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("order.tag")

class OrderController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(OrderController);

public:
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/platform/order/query-one",
        queryOneOrder, QUERY(UInt64, orderId), execQueryOneOrder(buildDetailQuery(orderId), authObject->getPayload()));
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.query-one.summary"),
        queryOneOrder, OrderDetailJsonVO::Wrapper, API_TAG,
        // Use the parameter already registered by QUERY.
        auto& parameter = info->queryParams["orderId"];
        parameter.description = ZH_WORDS_GETTER("order.field.orderId");
        parameter.addExample("default", oatpp::UInt64(EXAMPLE_ORDER_ID));
        info->description = ZH_WORDS_GETTER("order.query-one.description");
        info->responses.at(Status::CODE_200).addExample(
            "success", createOrderDetailExample(EXAMPLE_ORDER_ID));
    );

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.add-order.summary"),
        addOrder, OrderIdentityJsonVO::Wrapper, API_TAG,
        auto example = createAddExample();
        info->description = ZH_WORDS_GETTER("order.add-order.description");
        info->body.addExample("default", example);
        info->responses.at(Status::CODE_200).addExample(
            "success", createOrderIdentityExample(EXAMPLE_ORDER_ID));
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/order/add-order",
        addOrder, BODY_DTO(OrderAddDTO::Wrapper, dto), execAddOrder(dto, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.modify-order.summary"),
        modifyOrder, OrderIdentityJsonVO::Wrapper, API_TAG,
        auto example = createModifyExample();
        info->description = ZH_WORDS_GETTER("order.modify-order.description");
        info->body.addExample("default", example);
        info->responses.at(Status::CODE_200).addExample(
            "success", createOrderIdentityExample(example->orderId.getValue(0)));
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/order/modify-order",
        modifyOrder, BODY_DTO(OrderModifyDTO::Wrapper, dto), execModifyOrder(dto, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.assign-driver.summary"),
        assignDriver, OrderAssignDriverJsonVO::Wrapper, API_TAG,
        auto example = createAssignDriverExample();
        info->description = ZH_WORDS_GETTER("order.assign-driver.description");
        info->body.addExample("default", example);
        info->responses.at(Status::CODE_200).addExample(
            "success", createOrderAssignDriverExample(example));
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/order/assign-driver",
        assignDriver, BODY_DTO(OrderAssignDriverDTO::Wrapper, dto), execAssignDriver(dto, authObject->getPayload()));

private:
    static constexpr uint64_t EXAMPLE_ORDER_ID = 10001;

    static OrderDetailQuery::Wrapper buildDetailQuery(const UInt64& orderId);
    static OrderAddDTO::Wrapper createAddExample();
    static OrderModifyDTO::Wrapper createModifyExample();
    static OrderAssignDriverDTO::Wrapper createAssignDriverExample();
    static OrderDetailJsonVO::Wrapper createOrderDetailExample(uint64_t orderId);
    static OrderIdentityJsonVO::Wrapper createOrderIdentityExample(uint64_t orderId);
    static OrderAssignDriverJsonVO::Wrapper createOrderAssignDriverExample(
        const OrderAssignDriverDTO::Wrapper& dto);

    OrderDetailJsonVO::Wrapper execQueryOneOrder(const OrderDetailQuery::Wrapper& query, const PayloadDTO& payload);
    OrderIdentityJsonVO::Wrapper execAddOrder(const OrderAddDTO::Wrapper& dto, const PayloadDTO& payload);
    OrderIdentityJsonVO::Wrapper execModifyOrder(const OrderModifyDTO::Wrapper& dto, const PayloadDTO& payload);
    OrderAssignDriverJsonVO::Wrapper execAssignDriver(const OrderAssignDriverDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
