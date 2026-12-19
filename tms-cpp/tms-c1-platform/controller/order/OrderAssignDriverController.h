#pragma once
#ifndef _ORDERASSIGNDRIVERCONTROLLER_H_
#define _ORDERASSIGNDRIVERCONTROLLER_H_

#include "domain/dto/order/OrderAssignDriverDTO.h"
#include "domain/vo/order/OrderVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

// 本控制器所有接口的Swagger标签
#define API_TAG ZH_WORDS_GETTER("order.tag")

/**
 * 分配司机控制器。
 * 独立成类，避免多名组员同时修改OrderController产生合并冲突。
 */
class OrderAssignDriverController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(OrderAssignDriverController);
public:
	// 接口信息定义
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("order.assign-driver.summary"),
		assignDriver, OrderAssignDriverJsonVO::Wrapper, API_TAG);
	// 接口绑定
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/order/assign-driver", assignDriver,
		BODY_DTO(OrderAssignDriverDTO::Wrapper, dto), executeAssignDriver(dto, authObject->getPayload()));
private:
	// 执行分配司机请求，返回操作结果
	OrderAssignDriverJsonVO::Wrapper executeAssignDriver(const OrderAssignDriverDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_ORDERASSIGNDRIVERCONTROLLER_H_
