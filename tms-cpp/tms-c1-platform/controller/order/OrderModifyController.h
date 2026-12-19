#pragma once
#ifndef _ORDERMODIFYCONTROLLER_H_
#define _ORDERMODIFYCONTROLLER_H_

#include "domain/dto/order/OrderModifyDTO.h"
#include "domain/vo/order/OrderVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

// 本控制器所有接口的Swagger标签
#define API_TAG ZH_WORDS_GETTER("order.tag")

/**
 * 修改订单控制器。
 * 独立成类，避免多名组员同时修改OrderController产生合并冲突。
 */
class OrderModifyController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(OrderModifyController);
public:
	// 接口信息定义
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.modify-order.summary"),
		modifyOrder, OrderIdentityJsonVO::Wrapper, API_TAG);
	// 接口绑定
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/order/modify-order", modifyOrder,
		BODY_DTO(OrderModifyDTO::Wrapper, dto), executeModify(dto, authObject->getPayload()));
private:
	// 执行修改订单请求，返回操作结果
	OrderIdentityJsonVO::Wrapper executeModify(const OrderModifyDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_ORDERMODIFYCONTROLLER_H_
