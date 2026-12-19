/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 14:10:00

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
#include "BracketService.h"
#include "dao/data_selection/BracketDAO.h"

BracketNamePageDTO::Wrapper BracketService::listNameAll(const BracketQuery::Wrapper& query, int64_t enterpriseId)
{
	// 先建一个空页，查不到也要返回完整的分页信息
	auto pages = BracketNamePageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 先 count，没数据就不用再查列表
	BracketDAO dao;
	uint64_t count = dao.count(query, enterpriseId);
	if (count <= 0)
	{
		return pages;
	}

	// DO 转 DTO
	pages->total = count;
	pages->calcPages();
	std::list<BracketDO> result = dao.selectWithPage(query, enterpriseId);
	for (BracketDO& sub : result)
	{
		auto dto = BracketNameDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, bracketId, BracketId, bracketNo, BracketNo, bracketType, Type);
		pages->addData(dto);
	}
	return pages;
}
