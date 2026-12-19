#pragma once

#ifndef _DRIVER_OIL_CARD_LIST_CONTROLLER_
#define _DRIVER_OIL_CARD_LIST_CONTROLLER_

#include "ApiHelper.h"
#include "../../domain/query/freedom/DriverOilCardListQuery.h"
#include "../../domain/vo/freedom/DriverOilCardListVO.h"
#include "../../domain/dto/freedom/DriverOilCardListDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

using namespace oatpp;
using namespace oatpp::web::server;
using namespace oatpp::web::server::api;

class DriverOilCardListController : public oatpp::web::server::api::ApiController
{
public:
	API_ACCESS_DECLARE(DriverOilCardListController)

	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("data-selection.oil-card.summary"),
		DriverOilCardList,
		DriverOilCardListQuery,
		DriverOilCardListVO::Wrapper,
		ZH_WORDS_GETTER("data-selection.tag")
	)

	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/app/common/data-selection/query-oil-card",
		DriverOilCardList,//端点函数名，用于 Swagger 和代码生成
		QUERIES(QueryParams, queryParams),//接收 URL 查询参数
		// 不做 query -> DTO 映射：API_HANDLER_QUERY_PARAM 会把 URL 上每个参数都往
		// Query 对象里塞，遇到 DTO 里没声明的 key（如 pageIndex/pageSize/driver_id）
		// 直接抛 invalid unordered_map key，被兜底成 9994。本接口不需要任何查询条件。
		(void)queryParams;
		return createDtoResponse(
			Status::CODE_200,
			execDriverOilCardList(authObject->getPayload()));
	)//把 VO / DTO 序列化成 JSON 并返回

	DriverOilCardListVO::Wrapper execDriverOilCardList(
		const PayloadDTO& payload
	);
};

#include OATPP_CODEGEN_END(ApiController)
#endif // _DRIVER_OIL_CARD_LIST_CONTROLLER_