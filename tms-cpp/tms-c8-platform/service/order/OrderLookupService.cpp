/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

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
#include "OrderLookupService.h"
#include "dao/order/OrderLookupDAO.h"

#include <charconv>
#include <stdexcept>
#include <string_view>

namespace
{
template<class Page>
auto makePage(const PageQuery& query, std::uint64_t total)
{
	auto page = Page::createShared();
	page->rows = decltype(page->rows)::createShared();
	page->pageIndex = query.pageIndex;
	page->pageSize = query.pageSize;
	page->total = static_cast<std::int64_t>(total);
	page->calcPages();
	return page;
}

template<class Number>
bool parseNumber(std::string_view text, Number& value)
{
	if (text.empty() || text.front() < '0' || text.front() > '9')
	{
		return false;
	}
	const auto end = text.data() + text.size();
	const auto parsed = std::from_chars(text.data(), end, value);
	return parsed.ec == std::errc{} && parsed.ptr == end;
}

std::vector<std::int32_t> parseCodes(const oatpp::String& parameter, const char* name)
{
	std::vector<std::int32_t> codes;
	if (!parameter || parameter->empty())
	{
		return codes;
	}
	std::string_view remaining(*parameter);
	while (true)
	{
		const auto comma = remaining.find(',');
		std::int32_t code = 0;
		if (!parseNumber(remaining.substr(0, comma), code))
		{
			throw std::invalid_argument(name);
		}
		codes.push_back(code);
		if (comma == std::string_view::npos)
		{
			return codes;
		}
		remaining.remove_prefix(comma + 1);
	}
}

bool isCreationDate(std::string_view date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
	{
		return false;
	}

	unsigned year = 0;
	unsigned month = 0;
	unsigned day = 0;
	if (!parseNumber(date.substr(0, 4), year) || year < 1000 ||
		!parseNumber(date.substr(5, 2), month) || month < 1 || month > 12 ||
		!parseNumber(date.substr(8, 2), day) || day < 1)
	{
		return false;
	}

	constexpr unsigned DAYS_PER_MONTH[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	const bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	const unsigned lastDay = DAYS_PER_MONTH[month - 1] + (month == 2 && leapYear ? 1 : 0);
	return day <= lastDay;
}

#ifndef _RELEASE_DOC_
oatpp::String statusName(std::int32_t status, const std::map<std::string, std::string>& names)
{
	const auto name = names.find(std::to_string(status));
	if (name != names.end())
	{
		return name->second;
	}
	// The initial SQL does not populate this dictionary. Use the prototype's status labels.
	switch (status)
	{
	case 10: return ZH_WORDS_GETTER("order.list-status.waiting");
	case 20: return ZH_WORDS_GETTER("order.list-status.accepted");
	case 30: return ZH_WORDS_GETTER("order.list-status.in-transit");
	case 40: return ZH_WORDS_GETTER("order.list-status.delivered");
	case 50: return ZH_WORDS_GETTER("order.list-status.completed");
	case 90: return ZH_WORDS_GETTER("order.list-status.canceled");
	default: return ZH_WORDS_GETTER("order.list-status.unknown");
	}
}
#endif
}

oatpp::List<BusinessTypeOptionDTO::Wrapper> OrderLookupService::listBusinessTypes(
	std::int64_t enterpriseId) const
{
	auto result = oatpp::List<BusinessTypeOptionDTO::Wrapper>::createShared();
#ifdef _RELEASE_DOC_
	(void)enterpriseId;
	auto dto = BusinessTypeOptionDTO::createShared();
	dto->businessTypeId = 10001;
	dto->businessTypeName = ZH_WORDS_GETTER("order.list-example.businessTypeName");
	result->push_back(dto);
#else
	OrderLookupDAO dao;
	const auto rows = dao.listBusinessTypes(enterpriseId);
	for (const auto& row : rows)
	{
		auto dto = BusinessTypeOptionDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, row, businessTypeId, BusinessTypeId,
			businessTypeName, BusinessTypeName);
		result->push_back(dto);
	}
#endif
	return result;
}

oatpp::List<CabinetTypeOptionDTO::Wrapper> OrderLookupService::listCabinetTypes(
	std::int64_t enterpriseId) const
{
	auto result = oatpp::List<CabinetTypeOptionDTO::Wrapper>::createShared();
#ifdef _RELEASE_DOC_
	(void)enterpriseId;
	auto dto = CabinetTypeOptionDTO::createShared();
	dto->cabinetId = 20001;
	dto->cabinetName = "20GP";
	result->push_back(dto);
#else
	OrderLookupDAO dao;
	const auto rows = dao.listCabinetTypes(enterpriseId);
	for (const auto& row : rows)
	{
		auto dto = CabinetTypeOptionDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, row, cabinetId, CabinetId, cabinetName, CabinetName);
		result->push_back(dto);
	}
#endif
	return result;
}

GoodsPageDTO::Wrapper OrderLookupService::listGoods(std::int64_t enterpriseId,
	const GoodsLookupQuery::Wrapper& query) const
{
#ifdef _RELEASE_DOC_
	(void)enterpriseId;
	auto page = makePage<GoodsPageDTO>(*query.get(), 1);
	if (query->pageIndex == 1)
	{
		auto dto = GoodsOptionDTO::createShared();
		dto->goodsId = 30001;
		dto->goodsName = ZH_WORDS_GETTER("order.list-example.goodsName");
		dto->goodsType = ZH_WORDS_GETTER("order.list-example.goodsType");
		page->addData(dto);
	}
#else
	OrderLookupDAO dao;
	const auto result = dao.listGoods(enterpriseId, query->goodsKeyword.getValue({}),
		query->pageIndex.getValue(1), query->pageSize.getValue(10));
	auto page = makePage<GoodsPageDTO>(*query.get(), result.total);
	for (const auto& row : result.rows)
	{
		auto dto = GoodsOptionDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, row, goodsId, GoodsId, goodsName, GoodsName,
			goodsType, GoodsType);
		page->addData(dto);
	}
#endif
	return page;
}

OrderPageDTO::Wrapper OrderLookupService::listOrders(std::int64_t enterpriseId,
	const OrderListQuery::Wrapper& query) const
{
	OrderListFilter filter{
		query->orderKeyword.getValue({}),
		parseCodes(query->transportTypes, "transportTypes"),
		parseCodes(query->statuses, "statuses"),
		query->createdDate.getValue({})
	};
	if (!filter.createdDate.empty() && !isCreationDate(filter.createdDate))
	{
		throw std::invalid_argument("createdDate");
	}

#ifdef _RELEASE_DOC_
	(void)enterpriseId;
	auto page = makePage<OrderPageDTO>(*query.get(), 1);
	if (query->pageIndex == 1)
	{
		auto dto = OrderSummaryDTO::createShared();
		dto->orderId = 40001;
		dto->orderNo = "TDD202610220009";
		dto->shipperShortName = ZH_WORDS_GETTER("order.list-example.shipperName");
		dto->dispatcherName = ZH_WORDS_GETTER("order.list-example.dispatcherName");
		dto->status = 30;
		dto->statusName = ZH_WORDS_GETTER("order.list-example.statusName");
		dto->loadTime = "2026-10-22 11:44:00";
		dto->unloadTime = "2026-10-23 11:44:00";
		page->addData(dto);
	}
#else
	OrderLookupDAO dao;
	const auto result = dao.listOrders(enterpriseId, filter,
		query->pageIndex.getValue(1), query->pageSize.getValue(10));
	auto page = makePage<OrderPageDTO>(*query.get(), result.total);
	if (!result.rows.empty())
	{
		const auto names = dao.listOrderStatusNames();
		for (const auto& row : result.rows)
		{
			auto dto = OrderSummaryDTO::createShared();
			ZO_STAR_DOMAIN_DO_TO_DTO(dto, row.order, orderId, OrderId, orderNo, OrderNo,
				status, Status);
			dto->shipperShortName = row.shipperShortName;
			dto->dispatcherName = row.dispatcherName;
			dto->statusName = statusName(row.order.getStatus(), names);
			if (const auto loadTime = row.order.getLoadTimePtr())
			{
				dto->loadTime = *loadTime;
			}
			if (const auto unloadTime = row.order.getUnloadTimePtr())
			{
				dto->unloadTime = *unloadTime;
			}
			page->addData(dto);
		}
	}
#endif
	return page;
}
