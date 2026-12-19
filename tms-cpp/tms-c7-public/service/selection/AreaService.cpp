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
#include "AreaService.h"
#include "DbInit.h"
#include "dao/selection/AreaDAO.h"

#include <cctype>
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

oatpp::List<AreaNameDTO::Wrapper> AreaService::listChildren(const AreaChildrenQuery::Wrapper& query)
{
	auto rows = oatpp::List<AreaNameDTO::Wrapper>::createShared();
	if (!query) {
		return rows;
	}

	const std::string rawParent = trimAscii(query->parentCode ? query->parentCode.getValue("") : "");
	const std::string targetParentCode = rawParent.empty() ? std::string(AreaChildrenQuery::ROOT_PARENT_CODE) : rawParent;
	const std::string areaName = trimAscii(query->areaName ? query->areaName.getValue("") : "");
	if (!DbInit::getConnPool()) {
		throw std::runtime_error("Database connection pool is not initialized.");
	}

	// 按父级编码和地区名称条件查询直属子级地区列表
	AreaDAO dao;
	for (const AreaChildRow& item : dao.selectChildren(targetParentCode, areaName)) {
		auto dto = AreaNameDTO::createShared();
		dto->areaCode = item.areaCode;
		dto->areaName = item.areaName;
		dto->subCount = item.subCount;
		rows->push_back(dto);
	}
	return rows;
}
