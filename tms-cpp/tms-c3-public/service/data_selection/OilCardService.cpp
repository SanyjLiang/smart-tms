/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/29 20:20:00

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
#include "dao/data_selection/OilCardDAO.h"

oatpp::List<OilCardNameDTO::Wrapper> OilCardService::listByDriver(const OilCardQuery::Wrapper& query, int64_t enterpriseId)
{
	auto list = oatpp::List<OilCardNameDTO::Wrapper>::createShared();

	// driverId 是必填条件，值不对就当没有数据
	if (!query || !query->driverId)
	{
		return list;
	}
	int64_t driverId = static_cast<int64_t>(*query->driverId);
	if (driverId <= 0)
	{
		return list;
	}

	// enterpriseId 优先取请求参数，未传（0）时用 Token 里的企业
	int64_t effectiveEnterpriseId = enterpriseId;
	if (query->enterpriseId && static_cast<int64_t>(*query->enterpriseId) > 0)
	{
		effectiveEnterpriseId = static_cast<int64_t>(*query->enterpriseId);
	}

	// 查这个司机的卡，DO 转 DTO
	OilCardDAO dao;
	std::list<OilCardDO> result = dao.selectByDriverId(driverId, effectiveEnterpriseId);
	for (OilCardDO& sub : result)
	{
		auto dto = OilCardNameDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, oilCardId, OilCardId, oilCardNo, OilCardNo);
		list->push_back(dto);
	}
	return list;
}
