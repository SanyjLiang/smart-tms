#pragma once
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
#ifndef _NOTICE_DAO_
#define _NOTICE_DAO_
#include <cstdint>
#include <list>
#include <string>
#include "BaseDAO.h"
#include "../../domain/do/zhufu/t_noticeDO.h"
#include "../../domain/query/zhufu/GetNoticeListQuery.h"
#include "domain/dto/PayloadDTO.h"

/**
 * Database access object for t_notice.
 */
class NoticeDAO : public BaseDAO
{
private:
	// Build the visibility and filter condition shared by count and page query.
	std::string buildCondition(const GetNoticeListQuery::Wrapper& query, const PayloadDTO& payload,
		std::uint64_t employeeId, SqlParams& params);
public:
	// Count the notices visible to the caller and matching the filters.
	std::uint64_t count(const GetNoticeListQuery::Wrapper& query, const PayloadDTO& payload,
		std::uint64_t employeeId);
	// Query one page of notices visible to the caller, newest published first.
	std::list<t_noticeDO> selectWithPage(const GetNoticeListQuery::Wrapper& query, const PayloadDTO& payload,
		std::uint64_t employeeId, std::uint64_t pageSize, std::uint64_t offset);
};
#endif // !_NOTICE_DAO_
