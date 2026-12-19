/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/12/01 21:25:00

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
#include "DictService.h"
#include "DbInit.h"
#include "dao/selection/DictDAO.h"

#include <cctype>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace {

std::string trimAscii(const std::string& text)
{
	std::size_t begin = 0;
	while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) {
		++begin;
	}
	std::size_t end = text.size();
	while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
		--end;
	}
	return text.substr(begin, end - begin);
}

} // namespace

oatpp::List<DictOptionDTO::Wrapper> DictService::listOptions(const DictOptionsQuery::Wrapper& query)
{
	auto rows = oatpp::List<DictOptionDTO::Wrapper>::createShared();
	if (!query || !query->dictKeyCode) {
		return rows;
	}

	const std::string keyCode = trimAscii(query->dictKeyCode.getValue(""));
	const std::string keyword = trimAscii(query->keyword ? query->keyword.getValue("") : "");
	if (keyCode.empty()) {
		return rows;
	}
	if (!DbInit::getConnPool()) {
		throw std::runtime_error("Database connection pool is not initialized.");
	}

	DictDAO dao;
	const auto records = dao.selectOptionsByKeyCode(keyCode, keyword);
	for (const PtrDictValueDO& item : records) {
		if (!item) {
			continue;
		}
		auto dto = DictOptionDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, item, dictValueId, DictValueId, valueCode, ValueCode, valueName, ValueName, sort, Sort);
		rows->push_back(dto);
	}
	return rows;
}
