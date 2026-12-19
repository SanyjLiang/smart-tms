#pragma once

#ifndef _DRIVER_BANK_CARD_LIST_CONTROLLER_
#define _DRIVER_BANK_CARD_LIST_CONTROLLER_

#include "ApiHelper.h"
#include "../../domain/query/freedom/DriverBankCardListQuery.h"
#include "../../domain/vo/freedom/DriverBankCardListVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

using namespace oatpp;
using namespace oatpp::web::server;
using namespace oatpp::web::server::api;

class DriverBankCardListController : public oatpp::web::server::api::ApiController
{
public:
	API_ACCESS_DECLARE(DriverBankCardListController)

	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("data-selection.driver-bank.summary"),
		DriverBankCardList,
		DriverBankCardListQuery,
		DriverBankCardListVO::Wrapper,
		ZH_WORDS_GETTER("data-selection.tag")
	)

	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/app/common/data-selection/query-driver-bank",
		DriverBankCardList,//端点函数名，用于 Swagger 和代码生成
		QUERIES(QueryParams, queryParams),//接收 URL 查询参数
		// 司机身份只认 Token。原先 driverId 由前端传入且不传就查全部，
		// 等于任何人可以用自己的 Token 查别人的银行卡号，这里改为完全忽略客户端参数，
		// 同时避免 API_HANDLER_QUERY_PARAM 对未知 key 抛 9994。
		(void)queryParams;
		return createDtoResponse(
			Status::CODE_200,
			execDriverBankCardList(authObject->getPayload()));
	)

	DriverBankCardListVO::Wrapper execDriverBankCardList(
		const PayloadDTO& payload
	);
};

#include OATPP_CODEGEN_END(ApiController)
#endif // _DRIVER_BANK_CARD_LIST_CONTROLLER_