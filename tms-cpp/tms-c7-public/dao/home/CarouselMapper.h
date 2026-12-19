#pragma once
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
#ifndef HOME_CAROUSEL_MAPPER_H
#define HOME_CAROUSEL_MAPPER_H

#include "CarouselDAO.h"
#include "Mapper.h"
#include <cstdint>

/**
 * ResultSet mapper for active carousel banner columns of table t_pic.
 */
class CarouselMapper : public Mapper<CarouselBannerRow>
{
public:
	CarouselBannerRow mapper(ResultSet* resultSet) const override
	{
		CarouselBannerRow row;
		row.picId = static_cast<std::uint64_t>(resultSet->getUInt64("pic_id"));
		if (!resultSet->isNull("title")) {
			row.title = resultSet->getString("title").asStdString();
		}
		if (!resultSet->isNull("img_key")) {
			row.imgKey = resultSet->getString("img_key").asStdString();
		}
		row.seq = static_cast<std::uint32_t>(resultSet->getUInt("seq"));
		return row;
	}
};

#endif // HOME_CAROUSEL_MAPPER_H
