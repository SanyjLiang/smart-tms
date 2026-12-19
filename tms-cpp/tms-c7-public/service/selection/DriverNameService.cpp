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
#include "DriverNameService.h"
#include "DbInit.h"
#include "dao/selection/DriverNameDAO.h"

#include <cctype>
#include <cstdint>
#include <limits>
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

DriverNamePageDTO::Wrapper DriverNameService::listNamePage(
	std::uint64_t enterpriseId, const DriverNameQuery::Wrapper& query)
{
	const v_uint64 pageIndex = (query && query->pageIndex) ? query->pageIndex.getValue(0) : 0;
	const v_uint64 pageSize = (query && query->pageSize) ? query->pageSize.getValue(0) : 0;

	auto page = DriverNamePageDTO::createShared();
	auto rows = oatpp::List<DriverNameDTO::Wrapper>::createShared();
	page->initAll(pageIndex, pageSize, v_int64{0}, v_int64{0}, rows);

	if (enterpriseId == 0ULL || pageIndex == 0 || pageSize == 0) {
		return page;
	}

	const std::string driverName = trimAscii(query && query->driverName ? query->driverName.getValue("") : "");
	const std::string telephone = trimAscii(query && query->telephone ? query->telephone.getValue("") : "");
	if (!DbInit::getConnPool()) {
		throw std::runtime_error("Database connection pool is not initialized.");
	}
	DriverNameDAO dao;
	const std::uint64_t total = dao.countNameList(enterpriseId, driverName, telephone);
	if (total == 0ULL) {
		return page;
	}

	constexpr std::uint64_t maxI64 = static_cast<std::uint64_t>((std::numeric_limits<v_int64>::max)());
	page->total = static_cast<v_int64>(total > maxI64 ? maxI64 : total);
	page->calcPages();

	const std::uint64_t totalPages = static_cast<std::uint64_t>(page->pages.getValue(0));
	if (pageIndex > totalPages) {
		return page;
	}

	const auto records = dao.selectNameListWithPage(enterpriseId, driverName, telephone, pageIndex, pageSize);
	for (const DriverNameRow& row : records) {
		auto dto = DriverNameDTO::createShared();
		dto->driverId = row.driverId;
		dto->driverName = row.driverName;
		dto->telephone = row.telephone;
		page->addData(dto);
	}
	return page;
}
