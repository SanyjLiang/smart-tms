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
#include "AreaController.h"
#include "SelectionQueryUtil.h"
#include "service/selection/AreaService.h"

#include <exception>
#include <iostream>
#include <string>

namespace {

struct AreaExample {
	const char* areaCode;
	const char* parentCode;
	const char* nameDictKey;
};

// Static region hierarchy derived from zo_tms_init_area.sql for Swagger documentation only.
constexpr AreaExample AREAS[] = {
	{"110000", "0", "area.example.beijing"},
	{"110100", "110000", "area.example.beijing"},
	{"110101", "110100", "area.example.dongcheng"},
	{"110102", "110100", "area.example.xicheng"},
	{"120000", "0", "area.example.tianjin"},
	{"120100", "120000", "area.example.tianjin"},
	{"120101", "120100", "area.example.heping"},
	{"130000", "0", "area.example.hebei"},
	{"130100", "130000", "area.example.shijiazhuang"},
	{"130102", "130100", "area.example.changan"}
};

v_int32 countExampleDirectChildren(const std::string& areaCode)
{
	v_int32 count = 0;
	for (const auto& item : AREAS) {
		if (areaCode == item.parentCode) {
			++count;
		}
	}
	return count;
}

AreaNameDTO::Wrapper buildExampleNode(const AreaExample& item)
{
	auto dto = AreaNameDTO::createShared();
	dto->areaCode = item.areaCode;
	dto->areaName = ZH_WORDS_GETTER(item.nameDictKey);
	dto->subCount = countExampleDirectChildren(item.areaCode);
	return dto;
}

} // namespace

AreaNameListVO::Wrapper AreaController::makeTopLevelExample()
{
	auto rows = oatpp::List<AreaNameDTO::Wrapper>::createShared();
	for (const auto& item : AREAS) {
		if (std::string(item.parentCode) == AreaChildrenQuery::ROOT_PARENT_CODE) {
			rows->push_back(buildExampleNode(item));
		}
	}
	auto response = AreaNameListVO::createShared();
	response->success(rows);
	return response;
}

AreaNameListVO::Wrapper AreaController::makeFuzzyExample()
{
	auto rows = oatpp::List<AreaNameDTO::Wrapper>::createShared();
	const std::string keyword = ZH_WORDS_GETTER("area.example.fuzzy-keyword");
	for (const auto& item : AREAS) {
		const std::string itemName = ZH_WORDS_GETTER(item.nameDictKey);
		if (itemName.find(keyword) != std::string::npos) {
			rows->push_back(buildExampleNode(item));
		}
	}
	auto response = AreaNameListVO::createShared();
	response->success(rows);
	return response;
}

AreaNameListVO::Wrapper AreaController::makeErrorResponse(const std::string& message, int code)
{
	auto response = AreaNameListVO::createShared();
	auto emptyRows = oatpp::List<AreaNameDTO::Wrapper>::createShared();
	response->init(emptyRows, ResultStatus(message, code));
	return response;
}

AreaNameListVO::Wrapper AreaController::handleQueryChildren(const QueryParams& queryParams)
{
	auto query = AreaChildrenQuery::createShared();
	query->parentCode = AreaChildrenQuery::ROOT_PARENT_CODE;
	query->areaName = "";

	auto rawParentCode = queryParams.get("parentCode");
	if (rawParentCode && !rawParentCode->empty()) {
		std::string decodedParent;
		if (!selection_query_util::tryDecodeQueryText(rawParentCode->c_str(), decodedParent)) {
			return makeErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
		}
		const std::string trimmedParent = selection_query_util::trimAscii(decodedParent);
		v_uint32 parsedCode = 0;
		if (!selection_query_util::tryParseUInt32(trimmedParent, parsedCode)) {
			return makeErrorResponse(ZH_WORDS_GETTER("selection.error.area-parent-code"));
		}
		query->parentCode = trimmedParent;
	}

	auto rawAreaName = queryParams.get("areaName");
	if (rawAreaName && !rawAreaName->empty()) {
		std::string decodedName;
		if (!selection_query_util::tryDecodeQueryText(rawAreaName->c_str(), decodedName)) {
			return makeErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
		}
		query->areaName = selection_query_util::trimAscii(decodedName);
	}

	return execQueryChildren(query);
}

AreaNameListVO::Wrapper AreaController::execQueryChildren(const AreaChildrenQuery::Wrapper& query)
{
	if (!query) {
		return makeErrorResponse(ZH_WORDS_GETTER("selection.error.area-parent-code"));
	}
	const std::string errmsg = query->validate();
	if (!errmsg.empty()) {
		return makeErrorResponse(errmsg);
	}

	auto normalizedQuery = AreaChildrenQuery::createShared();
	const std::string rawParent = selection_query_util::trimAscii(
		query->parentCode ? query->parentCode.getValue("") : "");
	normalizedQuery->parentCode = rawParent.empty()
		? std::string(AreaChildrenQuery::ROOT_PARENT_CODE)
		: rawParent;
	normalizedQuery->areaName = selection_query_util::trimAscii(
		query->areaName ? query->areaName.getValue("") : "");

	try {
		auto rows = AreaService().listChildren(normalizedQuery);
		auto response = AreaNameListVO::createShared();
		response->success(rows);
		return response;
	}
	catch (const std::exception& ex) {
		std::cerr << "[AreaController] queryChildren failed: " << ex.what() << std::endl;
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
	catch (...) {
		std::cerr << "[AreaController] queryChildren failed: unknown exception" << std::endl;
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
}
