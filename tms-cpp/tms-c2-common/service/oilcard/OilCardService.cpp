/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/24 15:40:00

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
#include "OilCardService.h"
#include "dao/oilcard/OilCardDAO.h"
#include <stdexcept>

OilCardNameListVO::Wrapper OilCardService::queryNameList(const OilCardQuery::Wrapper& query, int64_t enterpriseId)
{
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}
	if (!query)
	{
		throw std::invalid_argument("query parameters are required");
	}
	const uint64_t driverId = query->driverId.getValue(0);
	if (driverId == 0)
	{
		throw std::invalid_argument("driverId is required");
	}
	const auto requested = query->enterpriseId.getValue(0);
	if (requested != 0 && requested != static_cast<uint64_t>(enterpriseId))
	{
		throw std::invalid_argument("enterprise does not match the current user");
	}
	OilCardDAO dao;
	const std::list<PtrOilCardDO> oilCards = dao.selectNameList(driverId, enterpriseId);
	// Convert the DO list into the response VO list
	auto vo = OilCardNameListVO::createShared();
	for (const auto& oilCard : oilCards)
	{
		auto item = OilCardNameVO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(item, oilCard,
			oilCardId, OilCardId, oilCardNo, OilCardNo);
		vo->data->push_back(item);
	}
	return vo;
}
