/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:45:00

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
#include "CarouselListService.h"

#include "dao/home/PicDAO.h"
#include "ServerInfo.h"
#include <stdexcept>
#include <string>

namespace
{
	// Compose the picture URL from the file key.
	// The file service prefix is kept in one place so it can be changed easily.
	std::string buildImageUrl(const std::string& imgKey)
	{
		if (imgKey.empty())
		{
			return "";
		}
		if (imgKey.rfind("http://", 0) == 0 || imgKey.rfind("https://", 0) == 0)
		{
			return imgKey;
		}
		std::string host = ServerInfo::getInstance().getDbHost();
		if (host.empty())
		{
			host = "127.0.0.1";
		}
		return "http://" + host + ":8088/" + imgKey;
	}
}

CarouselListDTO::Wrapper CarouselListService::queryList(
	const CarouselListQuery::Wrapper& query)
{
	if (!query)
	{
		throw std::invalid_argument("query is required");
	}

	// The type is optional, the default carousel type is 1
	const int32_t type = query->type ? query->type.getValue(1) : 1;
	if (type <= 0)
	{
		throw std::invalid_argument("type must be a positive integer");
	}

	PicDAO dao;
	const std::list<PtrPicDO> records = dao.selectEnabledByType(type);

	auto data = CarouselListDTO::createShared();
	for (const auto& record : records)
	{
		auto item = CarouselListItemDTO::createShared();
		item->picId = static_cast<v_uint64>(record->getPicId());
		item->title = record->getTitle();
		item->imageUrl = buildImageUrl(record->getImgKey());
		item->sequence = static_cast<v_int32>(record->getSeq());
		data->rows->push_back(item);
	}
	return data;
}
