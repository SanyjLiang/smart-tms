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
#include "DictController.h"
#include "SelectionQueryUtil.h"
#include "service/selection/DictService.h"

#include <exception>
#include <iostream>
#include <string>

namespace {

struct OptionExample {
	const char* keyCode;
	v_uint64 dictValueId;
	const char* valueCode;
	const char* valueNameDictKey;
	v_int32 sort;
};

// Static dictionary examples derived from zo_tms_init_dict.sql for Swagger documentation only.
constexpr OptionExample EXAMPLES[] = {
	{"vehicleType", 100001ULL, "Q10", "dict.example.heavy-tractor", 1},
	{"vehicleType", 100002ULL, "Q11", "dict.example.heavy-semi-tractor", 2},
	{"vehicleEnergyType", 100101ULL, "A", "dict.example.gasoline", 1},
	{"vehicleEnergyType", 100102ULL, "C", "dict.example.electric", 2}
};

} // namespace

DictOptionListVO::Wrapper DictController::makeSuccessExample()
{
	auto rows = oatpp::List<DictOptionDTO::Wrapper>::createShared();
	for (const auto& example : EXAMPLES) {
		if (std::string(example.keyCode) == DictOptionsQuery::DEFAULT_KEY_CODE) {
			auto row = DictOptionDTO::createShared();
			row->dictValueId = example.dictValueId;
			row->valueCode = example.valueCode;
			row->valueName = ZH_WORDS_GETTER(example.valueNameDictKey);
			row->sort = example.sort;
			rows->push_back(row);
		}
	}
	auto response = DictOptionListVO::createShared();
	response->success(rows);
	return response;
}

DictOptionListVO::Wrapper DictController::makeErrorResponse(const std::string& message, int code)
{
	auto response = DictOptionListVO::createShared();
	auto emptyRows = oatpp::List<DictOptionDTO::Wrapper>::createShared();
	response->init(emptyRows, ResultStatus(message, code));
	return response;
}

DictOptionListVO::Wrapper DictController::handleQueryOptions(const QueryParams& queryParams)
{
	auto query = DictOptionsQuery::createShared();
	query->dictKeyCode = "";
	query->keyword = "";

	auto rawKeyCode = queryParams.get("dictKeyCode");
	if (rawKeyCode) {
		std::string decoded;
		if (!selection_query_util::tryDecodeQueryText(rawKeyCode->c_str(), decoded)) {
			return makeErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
		}
		query->dictKeyCode = selection_query_util::trimAscii(decoded);
	}

	auto rawKeyword = queryParams.get("keyword");
	if (rawKeyword) {
		std::string decoded;
		if (!selection_query_util::tryDecodeQueryText(rawKeyword->c_str(), decoded)) {
			return makeErrorResponse(ZH_WORDS_GETTER("selection.error.query-encoding"));
		}
		query->keyword = selection_query_util::trimAscii(decoded);
	}
	return execQueryOptions(query);
}

DictOptionListVO::Wrapper DictController::execQueryOptions(const DictOptionsQuery::Wrapper& query)
{
	if (!query) {
		return makeErrorResponse(ZH_WORDS_GETTER("selection.error.dict-key-code"));
	}
	const std::string errmsg = query->validate();
	if (!errmsg.empty()) {
		return makeErrorResponse(errmsg);
	}

	auto normalizedQuery = DictOptionsQuery::createShared();
	normalizedQuery->dictKeyCode = selection_query_util::trimAscii(query->dictKeyCode.getValue(""));
	normalizedQuery->keyword = selection_query_util::trimAscii(query->keyword ? query->keyword.getValue("") : "");

	try {
		auto rows = DictService().listOptions(normalizedQuery);
		auto response = DictOptionListVO::createShared();
		response->success(rows);
		return response;
	}
	catch (const std::exception& ex) {
		std::cerr << "[DictController] queryOptions failed: " << ex.what() << std::endl;
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
	catch (...) {
		std::cerr << "[DictController] queryOptions failed: unknown exception" << std::endl;
		return makeErrorResponse(
			ZH_WORDS_GETTER("selection.error.service-unavailable"),
			RS_SERVER_ERROR.getCode());
	}
}
