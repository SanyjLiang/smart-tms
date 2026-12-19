/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 23:16:00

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
#include "NameSelectionController.h"
#include "SelectionQueryUtil.h"
#include "service/selection/DriverNameService.h"
#include "service/selection/ShipperService.h"

#include <exception>
#include <iostream>
#include <string>

namespace {

enum class QueryParseStatus {
	OK,
	INVALID_PAGINATION,
	INVALID_ENCODING
};

struct ShipperExample {
	v_uint64 shipperId;
	const char* consignorDictKey;
};

struct DriverExample {
	v_uint64 driverId;
	const char* driverNameDictKey;
	const char* telephone;
};

// Static shipper examples for Swagger documentation only.
constexpr ShipperExample SHIPPERS[] = {
	{1900000000000000001ULL, "shipper.example.east-name"},
	{1900000000000000002ULL, "shipper.example.south-name"},
	{1900000000000000003ULL, "shipper.example.trade-name"}
};

// Static driver examples for Swagger documentation only.
constexpr DriverExample DRIVERS[] = {
	{1900000000000000101ULL, "driver.example.driver-a", "13800138001"},
	{1900000000000000102ULL, "driver.example.driver-b", "13800138002"},
	{1900000000000000103ULL, "driver.example.driver-c", "13900139003"}
};

template<class QueryType>
QueryParseStatus parsePaginationQuery(const oatpp::web::protocol::http::QueryParams& queryParams,
                                      typename QueryType::Wrapper& query)
{
	query = QueryType::createShared();
	query->pageIndex = 1;
	query->pageSize = 10;

	auto rawPageIndex = queryParams.get("pageIndex");
	if (rawPageIndex) {
		std::string decoded;
		if (!selection_query_util::tryDecodeQueryText(rawPageIndex->c_str(), decoded)) {
			return QueryParseStatus::INVALID_ENCODING;
		}
		v_uint64 parsed = 0;
		if (!selection_query_util::tryParsePositiveUInt64(selection_query_util::trimAscii(decoded), parsed)) {
			return QueryParseStatus::INVALID_PAGINATION;
		}
		query->pageIndex = parsed;
	}

	auto rawPageSize = queryParams.get("pageSize");
	if (rawPageSize) {
		std::string decoded;
		if (!selection_query_util::tryDecodeQueryText(rawPageSize->c_str(), decoded)) {
			return QueryParseStatus::INVALID_ENCODING;
		}
		v_uint64 parsed = 0;
		if (!selection_query_util::tryParsePositiveUInt64(selection_query_util::trimAscii(decoded), parsed)) {
			return QueryParseStatus::INVALID_PAGINATION;
		}
		query->pageSize = parsed;
	}

	return QueryParseStatus::OK;
}

QueryParseStatus readOptionalQueryParam(const oatpp::web::protocol::http::QueryParams& queryParams,
                                        const char* name, oatpp::String& target)
{
	target = "";
	auto raw = queryParams.get(name);
	if (raw && !raw->empty()) {
		std::string decoded;
		if (!selection_query_util::tryDecodeQueryText(raw->c_str(), decoded)) {
			return QueryParseStatus::INVALID_ENCODING;
		}
		target = selection_query_util::trimAscii(decoded);
	}
	return QueryParseStatus::OK;
}

template<class Page, class Row>
typename Page::Wrapper makeEmptyPage()
{
	auto page = Page::createShared();
	auto emptyRows = oatpp::List<typename Row::Wrapper>::createShared();
	page->initAll(v_uint64{1}, v_uint64{10}, v_int64{0}, v_int64{0}, emptyRows);
	return page;
}

} // namespace

ShipperNamePageVO::Wrapper NameSelectionController::makeShipperSuccessExample()
{
	auto rows = oatpp::List<ShipperNameDTO::Wrapper>::createShared();
	for (const auto& item : SHIPPERS) {
		auto row = ShipperNameDTO::createShared();
		row->shipperId = item.shipperId;
		row->consignor = ZH_WORDS_GETTER(item.consignorDictKey);
		rows->push_back(row);
	}
	auto page = ShipperNamePageDTO::createShared();
	page->initAll(v_uint64{1}, v_uint64{10}, static_cast<v_int64>(rows->size()), v_int64{0}, rows);
	page->calcPages();

	auto response = ShipperNamePageVO::createShared();
	response->success(page);
	return response;
}

DriverNamePageVO::Wrapper NameSelectionController::makeDriverSuccessExample()
{
	auto rows = oatpp::List<DriverNameDTO::Wrapper>::createShared();
	for (const auto& item : DRIVERS) {
		auto row = DriverNameDTO::createShared();
		row->driverId = item.driverId;
		row->driverName = ZH_WORDS_GETTER(item.driverNameDictKey);
		row->telephone = item.telephone;
		rows->push_back(row);
	}
	auto page = DriverNamePageDTO::createShared();
	page->initAll(v_uint64{1}, v_uint64{10}, static_cast<v_int64>(rows->size()), v_int64{0}, rows);
	page->calcPages();

	auto response = DriverNamePageVO::createShared();
	response->success(page);
	return response;
}

ShipperNamePageVO::Wrapper NameSelectionController::makeShipperErrorResponse(const std::string& message, int code)
{
	auto response = ShipperNamePageVO::createShared();
	response->init(makeEmptyPage<ShipperNamePageDTO, ShipperNameDTO>(), ResultStatus(message, code));
	return response;
}

DriverNamePageVO::Wrapper NameSelectionController::makeDriverErrorResponse(const std::string& message, int code)
{
	auto response = DriverNamePageVO::createShared();
	response->init(makeEmptyPage<DriverNamePageDTO, DriverNameDTO>(), ResultStatus(message, code));
	return response;
}

ShipperNamePageVO::Wrapper NameSelectionController::handleQueryShipperNames(
	const QueryParams& queryParams, const PayloadDTO& payload)
{
	if (payload.getEnterpriseId() <= 0) {
		return makeShipperErrorResponse(
			ZH_WORDS_GETTER("selection.error.enterprise-required"),
			RS_UNAUTHORIZED.getCode());
	}

	ShipperNameQuery::Wrapper query;
	auto status = parsePaginationQuery<ShipperNameQuery>(queryParams, query);
	if (status == QueryParseStatus::OK) {
		status = readOptionalQueryParam(queryParams, "consignor", query->consignor);
	}
	if (status == QueryParseStatus::INVALID_ENCODING) {
		return makeShipperErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
	}
	if (status == QueryParseStatus::INVALID_PAGINATION) {
		return makeShipperErrorResponse(ZH_WORDS_GETTER("selection.error.pagination"));
	}
	return execQueryShipperNames(query, payload);
}

DriverNamePageVO::Wrapper NameSelectionController::handleQueryDriverNames(
	const QueryParams& queryParams, const PayloadDTO& payload)
{
	if (payload.getEnterpriseId() <= 0) {
		return makeDriverErrorResponse(
			ZH_WORDS_GETTER("selection.error.enterprise-required"),
			RS_UNAUTHORIZED.getCode());
	}

	DriverNameQuery::Wrapper query;
	auto status = parsePaginationQuery<DriverNameQuery>(queryParams, query);
	if (status == QueryParseStatus::OK) {
		status = readOptionalQueryParam(queryParams, "driverName", query->driverName);
	}
	if (status == QueryParseStatus::OK) {
		status = readOptionalQueryParam(queryParams, "telephone", query->telephone);
	}
	if (status == QueryParseStatus::INVALID_ENCODING) {
		return makeDriverErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
	}
	if (status == QueryParseStatus::INVALID_PAGINATION) {
		return makeDriverErrorResponse(ZH_WORDS_GETTER("selection.error.pagination"));
	}
	return execQueryDriverNames(query, payload);
}

ShipperNamePageVO::Wrapper NameSelectionController::execQueryShipperNames(
	const ShipperNameQuery::Wrapper& query, const PayloadDTO& payload)
{
	if (payload.getEnterpriseId() <= 0) {
		return makeShipperErrorResponse(
			ZH_WORDS_GETTER("selection.error.enterprise-required"),
			RS_UNAUTHORIZED.getCode());
	}
	if (!query) {
		return makeShipperErrorResponse(ZH_WORDS_GETTER("selection.error.pagination"));
	}
	const std::string errmsg = query->validate();
	if (!errmsg.empty()) {
		return makeShipperErrorResponse(errmsg);
	}

	auto normalizedQuery = ShipperNameQuery::createShared();
	normalizedQuery->pageIndex = query->pageIndex;
	normalizedQuery->pageSize = query->pageSize;
	normalizedQuery->consignor = selection_query_util::trimAscii(
		query->consignor ? query->consignor.getValue("") : "");

	try {
		auto page = ShipperService().listNamePage(
			static_cast<std::uint64_t>(payload.getEnterpriseId()), normalizedQuery);
		auto response = ShipperNamePageVO::createShared();
		response->success(page);
		return response;
	}
	catch (const std::exception& ex) {
		std::cerr << "[NameSelectionController] queryShipperNames failed: " << ex.what() << std::endl;
		return makeShipperErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
	catch (...) {
		std::cerr << "[NameSelectionController] queryShipperNames failed: unknown exception" << std::endl;
		return makeShipperErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
}

DriverNamePageVO::Wrapper NameSelectionController::execQueryDriverNames(
	const DriverNameQuery::Wrapper& query, const PayloadDTO& payload)
{
	if (payload.getEnterpriseId() <= 0) {
		return makeDriverErrorResponse(
			ZH_WORDS_GETTER("selection.error.enterprise-required"),
			RS_UNAUTHORIZED.getCode());
	}
	if (!query) {
		return makeDriverErrorResponse(ZH_WORDS_GETTER("selection.error.pagination"));
	}
	const std::string errmsg = query->validate();
	if (!errmsg.empty()) {
		return makeDriverErrorResponse(errmsg);
	}

	auto normalizedQuery = DriverNameQuery::createShared();
	normalizedQuery->pageIndex = query->pageIndex;
	normalizedQuery->pageSize = query->pageSize;
	normalizedQuery->driverName = selection_query_util::trimAscii(
		query->driverName ? query->driverName.getValue("") : "");
	normalizedQuery->telephone = selection_query_util::trimAscii(
		query->telephone ? query->telephone.getValue("") : "");

	try {
		auto page = DriverNameService().listNamePage(
			static_cast<std::uint64_t>(payload.getEnterpriseId()), normalizedQuery);
		auto response = DriverNamePageVO::createShared();
		response->success(page);
		return response;
	}
	catch (const std::exception& ex) {
		std::cerr << "[NameSelectionController] queryDriverNames failed: " << ex.what() << std::endl;
		return makeDriverErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
	catch (...) {
		std::cerr << "[NameSelectionController] queryDriverNames failed: unknown exception" << std::endl;
		return makeDriverErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
}
