#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
#ifndef _ORDER_LOOKUP_CONTROLLER_H_
#define _ORDER_LOOKUP_CONTROLLER_H_

#include <cstdint>

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/order/GoodsLookupQuery.h"
#include "domain/query/order/OrderListQuery.h"
#include "domain/dto/order/OrderLookupDTO.h"
#include "domain/vo/order/OrderLookupVO.h"
#ifdef _RELEASE_DOC_
#include "service/order/OrderLookupService.h"
#endif

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("order.tag")

/**
 * Order lookup controller of the platform side.
 * Supplies the option lists and the order list used by the order page.
 */
class OrderLookupController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(OrderLookupController);

public:
	// 1.1 Describe the business type option interface
	ENDPOINT_INFO(queryBusinessTypes) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order.business-types.summary"),
			BusinessTypesJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order.business-types.description");
		describeErrors(*info);
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description,
			docResponse<BusinessTypesJsonVO>(OrderLookupService().listBusinessTypes(1)));
#endif
	}
	// 1.2 Bind the business type option interface
	ENDPOINT(API_M_GET, "/app/platform/order/query-business-types", queryBusinessTypes, API_HANDLER_AUTH_PARAME) {
		return execQueryBusinessTypes(authObject->getPayload().getEnterpriseId());
	}

	// 2.1 Describe the cabinet type option interface
	ENDPOINT_INFO(queryCabinetTypes) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order.cabinet-types.summary"),
			CabinetTypesJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order.cabinet-types.description");
		describeErrors(*info);
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description,
			docResponse<CabinetTypesJsonVO>(OrderLookupService().listCabinetTypes(1)));
#endif
	}
	// 2.2 Bind the cabinet type option interface
	ENDPOINT(API_M_GET, "/app/platform/order/query-cabinet-types", queryCabinetTypes, API_HANDLER_AUTH_PARAME) {
		return execQueryCabinetTypes(authObject->getPayload().getEnterpriseId());
	}

	// 3.1 Describe the goods name option interface
	ENDPOINT_INFO(queryGoods) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order.goods.summary"),
			GoodsPageJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order.goods.description");
		API_DEF_QUERY_PARAM_BUILD(GoodsLookupQuery);
		describePagination(*info);
		info->queryParams["goodsKeyword"].addExample("matching",
			oatpp::String(ZH_WORDS_GETTER("order.list-example.goodsName")));
		describeErrors(*info);
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description,
			docResponse<GoodsPageJsonVO>(OrderLookupService().listGoods(1, GoodsLookupQuery::createShared())));
#endif
	}
	// 3.2 Bind the goods name option interface
	ENDPOINT(API_M_GET, "/app/platform/order/query-goods", queryGoods, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		return execQueryGoods(authObject->getPayload().getEnterpriseId(), queryParams);
	}

	// 4.1 Describe the order list interface
	ENDPOINT_INFO(queryOrders) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order.list.summary"),
			OrdersPageJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order.list.description");
		API_DEF_QUERY_PARAM_BUILD(OrderListQuery);
		describePagination(*info);
		info->queryParams["orderKeyword"].addExample("matching", oatpp::String("TDD202610220009"));
		info->queryParams["transportTypes"].addExample("format", oatpp::String("1,2"));
		info->queryParams["statuses"].addExample("format", oatpp::String("30,50"));
		info->queryParams["createdDate"].addExample("format", oatpp::String("2026-10-22"));
		describeErrors(*info);
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description,
			docResponse<OrdersPageJsonVO>(OrderLookupService().listOrders(1, OrderListQuery::createShared())));
#endif
	}
	// 4.2 Bind the order list interface
	ENDPOINT(API_M_GET, "/app/platform/order/query-all", queryOrders, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		return execQueryOrders(authObject->getPayload().getEnterpriseId(), queryParams);
	}

private:
	// Override the pagination parameter description with the order lookup dictionary entries
	static void describePagination(oatpp::web::server::api::Endpoint::Info& info);
	static void describeErrors(oatpp::web::server::api::Endpoint::Info& info);
#ifdef _RELEASE_DOC_
	// Append a JSON sample of the documented response to the endpoint description
	static void appendResponseExample(oatpp::String& description, const oatpp::Void& example);
	template<class VO, class Data>
	static typename VO::Wrapper docResponse(const Data& data)
	{
		auto result = VO::createShared();
		result->success(data);
		return result;
	}
#endif

	template<class VO, class Read>
	std::shared_ptr<OutgoingResponse> respondToLookup(std::int64_t enterpriseId, Read read);

	std::shared_ptr<OutgoingResponse> execQueryBusinessTypes(std::int64_t enterpriseId);
	std::shared_ptr<OutgoingResponse> execQueryCabinetTypes(std::int64_t enterpriseId);
	std::shared_ptr<OutgoingResponse> execQueryGoods(std::int64_t enterpriseId, const QueryParams& params);
	std::shared_ptr<OutgoingResponse> execQueryOrders(std::int64_t enterpriseId, const QueryParams& params);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_ORDER_LOOKUP_CONTROLLER_H_
