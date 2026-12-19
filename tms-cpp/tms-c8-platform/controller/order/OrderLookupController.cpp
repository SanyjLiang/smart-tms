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
#include "stdafx.h"
#include "OrderLookupController.h"
#include "service/order/OrderLookupService.h"

#include <charconv>
#include <stdexcept>

namespace
{
using oatpp::web::protocol::http::QueryParams;

std::string readText(const QueryParams& params, const char* name)
{
	const auto raw = params.get(name);
	return raw ? URIUtil::urlDecode(*raw) : std::string{};
}

void readPageValue(const QueryParams& params, const char* name, oatpp::UInt64& value)
{
	if (!params.get(name))
	{
		return;
	}
	const auto text = readText(params, name);
	std::uint64_t number = 0;
	const auto end = text.data() + text.size();
	const auto parsed = std::from_chars(text.data(), end, number);
	if (parsed.ec != std::errc{} || parsed.ptr != end || number == 0)
	{
		throw std::invalid_argument(name);
	}
	value = number;
}

void readPagination(const QueryParams& params, PageQuery& query)
{
	readPageValue(params, "pageIndex", query.pageIndex);
	readPageValue(params, "pageSize", query.pageSize);
	if (query.pageSize.getValue(0) > 100)
	{
		throw std::invalid_argument("pageSize");
	}
}
}

void OrderLookupController::describePagination(oatpp::web::server::api::Endpoint::Info& info)
{
	auto& pageIndex = info.queryParams["pageIndex"];
	pageIndex.description = ZH_WORDS_GETTER("order.list-field.pageIndex");
	pageIndex.required = false;
	auto& pageSize = info.queryParams["pageSize"];
	pageSize.description = ZH_WORDS_GETTER("order.list-field.pageSize");
	pageSize.required = false;
}

void OrderLookupController::describeErrors(oatpp::web::server::api::Endpoint::Info& info)
{
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json");
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_403, "application/json");
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_500, "application/json");
}

#ifdef _RELEASE_DOC_
void OrderLookupController::appendResponseExample(oatpp::String& description, const oatpp::Void& example)
{
	// The bundled Swagger generator preserves endpoint descriptions.
	// Qualify the mapper types explicitly: unqualified names would resolve to the
	// controller member functions inherited from ApiController.
	auto config = oatpp::parser::json::mapping::Serializer::Config::createShared();
	config->useBeautifier = true;
	const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared(
		config, oatpp::parser::json::mapping::Deserializer::Config::createShared());
	const auto json = mapper->writeToString(example);
	description = *description + "\n\n```json\n" + *json + "\n```";
}
#endif

template<class VO, class Read>
std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::respondToLookup(
	std::int64_t enterpriseId, Read read)
{
	auto result = VO::createShared();
#ifndef _RELEASE_DOC_
	if (enterpriseId <= 0)
	{
		result->setStatus(RS_FORBIDDEN);
		return createDtoResponse(Status::CODE_403, result);
	}
#else
	(void)enterpriseId;
#endif
	try
	{
		result->success(read());
		return createDtoResponse(Status::CODE_200, result);
	}
	catch (const std::invalid_argument& error)
	{
		result->setStatus(RS_PARAMS_INVALID);
		result->message = result->message.getValue({}) + " (" + error.what() + ")";
		return createDtoResponse(Status::CODE_400, result);
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("OrderLookupController", "Order lookup failed: %s", error.what());
		result->setStatus(RS_SERVER_ERROR);
		return createDtoResponse(Status::CODE_500, result);
	}
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryBusinessTypes(
	std::int64_t enterpriseId)
{
	return respondToLookup<BusinessTypesJsonVO>(enterpriseId, [=]
	{
		return OrderLookupService().listBusinessTypes(enterpriseId);
	});
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryCabinetTypes(
	std::int64_t enterpriseId)
{
	return respondToLookup<CabinetTypesJsonVO>(enterpriseId, [=]
	{
		return OrderLookupService().listCabinetTypes(enterpriseId);
	});
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryGoods(
	std::int64_t enterpriseId, const QueryParams& params)
{
	return respondToLookup<GoodsPageJsonVO>(enterpriseId, [&]
	{
		auto query = GoodsLookupQuery::createShared();
		readPagination(params, *query.get());
		query->goodsKeyword = readText(params, "goodsKeyword");
		return OrderLookupService().listGoods(enterpriseId, query);
	});
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryOrders(
	std::int64_t enterpriseId, const QueryParams& params)
{
	return respondToLookup<OrdersPageJsonVO>(enterpriseId, [&]
	{
		auto query = OrderListQuery::createShared();
		readPagination(params, *query.get());
		query->orderKeyword = readText(params, "orderKeyword");
		query->transportTypes = readText(params, "transportTypes");
		query->statuses = readText(params, "statuses");
		query->createdDate = readText(params, "createdDate");
		return OrderLookupService().listOrders(enterpriseId, query);
	});
}
