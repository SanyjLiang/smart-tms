/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 16:45:00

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
#include "CarouselListController.h"
#include "../selection/SelectionQueryUtil.h"
#include "service/home/CarouselService.h"

#include <exception>
#include <iostream>
#include <limits>
#include <string>

namespace {

struct CarouselExample {
	v_int32 type;
	v_uint64 picId;
	const char* titleDictKey;
	const char* imageUrl;
	v_int32 sequence;
};

// Static carousel banner examples for Swagger documentation only.
constexpr CarouselExample EXAMPLES[] = {
	{CarouselListQuery::PLATFORM_TYPE, 30001ULL, "home.example.platform-1", "https://example.com/carousel/platform-1.png", 1},
	{CarouselListQuery::PLATFORM_TYPE, 30002ULL, "home.example.platform-2", "https://example.com/carousel/platform-2.png", 2},
	{CarouselListQuery::PLATFORM_TYPE, 30003ULL, "home.example.platform-3", "https://example.com/carousel/platform-3.png", 3},
	{CarouselListQuery::DRIVER_TYPE, 30101ULL, "home.example.driver-1", "https://example.com/carousel/driver-1.png", 1},
	{CarouselListQuery::DRIVER_TYPE, 30102ULL, "home.example.driver-2", "https://example.com/carousel/driver-2.png", 2},
	{CarouselListQuery::DRIVER_TYPE, 30103ULL, "home.example.driver-3", "https://example.com/carousel/driver-3.png", 3}
};

} // namespace

CarouselListJsonVO::Wrapper CarouselListController::makeExampleResponse(v_int32 type)
{
	auto data = CarouselListDTO::createShared();
	data->rows = oatpp::List<CarouselListItemDTO::Wrapper>::createShared();
	for (const auto& example : EXAMPLES) {
		if (example.type == type) {
			auto item = CarouselListItemDTO::createShared();
			item->picId = example.picId;
			item->title = ZH_WORDS_GETTER(example.titleDictKey);
			item->imageUrl = example.imageUrl;
			item->sequence = example.sequence;
			data->rows->push_back(item);
		}
	}
	auto result = CarouselListJsonVO::createShared();
	result->success(data);
	return result;
}

CarouselListJsonVO::Wrapper CarouselListController::makeErrorResponse(const std::string& message, int code)
{
	auto data = CarouselListDTO::createShared();
	data->rows = oatpp::List<CarouselListItemDTO::Wrapper>::createShared();
	auto response = CarouselListJsonVO::createShared();
	response->init(data, ResultStatus(message, code));
	return response;
}

CarouselListJsonVO::Wrapper CarouselListController::handleQueryCarouselList(
	const QueryParams& queryParams, const PayloadDTO& payload)
{
	if (payload.getEnterpriseId() <= 0) {
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.enterprise-required"),
			RS_UNAUTHORIZED.getCode());
	}

	auto query = CarouselListQuery::createShared();
	query->type = CarouselListQuery::PLATFORM_TYPE;

	auto rawType = queryParams.get("type");
	if (rawType && !rawType->empty()) {
		std::string decoded;
		if (!selection_query_util::tryDecodeQueryText(rawType->c_str(), decoded)) {
			return makeErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
		}
		std::uint32_t parsed = 0;
		if (!selection_query_util::tryParseUInt32(selection_query_util::trimAscii(decoded), parsed) ||
			parsed > static_cast<std::uint32_t>((std::numeric_limits<v_int32>::max)())) {
			return makeErrorResponse(ZH_WORDS_GETTER("home.error.carousel-type"));
		}
		query->type = static_cast<v_int32>(parsed);
	}

	return execQueryCarouselList(query, payload);
}

CarouselListJsonVO::Wrapper CarouselListController::execQueryCarouselList(
	const CarouselListQuery::Wrapper& query, const PayloadDTO& payload)
{
	if (payload.getEnterpriseId() <= 0) {
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.enterprise-required"),
			RS_UNAUTHORIZED.getCode());
	}
	if (!query) {
		return makeErrorResponse(ZH_WORDS_GETTER("home.error.carousel-type"));
	}
	const std::string errmsg = query->validate();
	if (!errmsg.empty()) {
		return makeErrorResponse(errmsg);
	}

	try {
		auto data = CarouselService().listBanners(
			static_cast<std::uint64_t>(payload.getEnterpriseId()), query);
		auto result = CarouselListJsonVO::createShared();
		result->success(data);
		return result;
	}
	catch (const std::exception& ex) {
		std::cerr << "[CarouselListController] queryCarouselList failed: " << ex.what() << std::endl;
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
	catch (...) {
		std::cerr << "[CarouselListController] queryCarouselList failed: unknown exception" << std::endl;
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
}
