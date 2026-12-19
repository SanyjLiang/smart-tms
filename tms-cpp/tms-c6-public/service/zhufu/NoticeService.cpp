/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/29 10:00:00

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
#include <charconv>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include "NoticeService.h"
#include "../../dao/zhufu/NoticeDAO.h"

namespace
{
	// t_notice stores bigint ids as strings in the DO, convert them for the DTO.
	std::uint64_t toUInt64(const std::string& value)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			return static_cast<std::uint64_t>(std::stoull(value));
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}

	// Parse the caller id carried by the token, 0 when it is not numeric.
	std::uint64_t parseId(const std::string& value)
	{
		std::uint64_t id = 0;
		const auto* end = value.data() + value.size();
		const auto parsed = std::from_chars(value.data(), end, id);
		return parsed.ec == std::errc{} && parsed.ptr == end ? id : 0;
	}
}

GetNoticeListPageDTO::Wrapper NoticeService::queryNoticeList(const GetNoticeListQuery::Wrapper& query,
	const PayloadDTO& payload)
{
	// The caller must belong to an enterprise and be a platform user or a driver.
	if (payload.getEnterpriseId() == 0 ||
		(payload.getUserType() != 1 && payload.getUserType() != 2))
	{
		throw std::invalid_argument("Invalid notice reader");
	}
	if (!query || query->noticePushType.getValue(0) != payload.getUserType())
	{
		throw std::invalid_argument("Notice push type must match the reader");
	}
	const auto pageIndex = static_cast<std::uint64_t>(query->pageIndex.getValue(0));
	const auto pageSize = static_cast<std::uint64_t>(query->pageSize.getValue(0));
	if (pageIndex == 0 || pageSize == 0 ||
		pageIndex - 1 > (std::numeric_limits<std::uint64_t>::max)() / pageSize)
	{
		throw std::invalid_argument("Invalid notice pagination");
	}
	// Only an employee id is meaningful for the visible range of a platform user.
	const auto employeeId = payload.getUserType() == 1 ? parseId(payload.getId()) : 0;

	NoticeDAO dao;
	const auto total = dao.count(query, payload, employeeId);
	if (total > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
	{
		throw std::runtime_error("Notice count is outside the response field range");
	}

	auto page = GetNoticeListPageDTO::createShared();
	page->pageIndex = pageIndex;
	page->pageSize = pageSize;
	page->total = static_cast<std::int64_t>(total);
	page->calcPages();
	page->rows = oatpp::List<GetNoticeListDTO::Wrapper>::createShared();

	const auto offset = (pageIndex - 1) * pageSize;
	if (offset >= total)
	{
		return page;
	}

	const auto rows = dao.selectWithPage(query, payload, employeeId, pageSize, offset);
	for (auto& row : rows)
	{
		auto dto = GetNoticeListDTO::createShared();
		dto->noticeId = toUInt64(row.getNoticeId());
		dto->title = row.getTitle();
		dto->noticeTypeId = toUInt64(row.getNoticeTypeId());
		dto->publishTime = row.getPublishTime();
		dto->author = row.getAuthor();
		page->addData(dto);
	}
	return page;
}
