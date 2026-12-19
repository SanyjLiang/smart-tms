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
#ifndef HOME_CAROUSEL_DAO_H
#define HOME_CAROUSEL_DAO_H

#include "BaseDAO.h"
#include <cstdint>
#include <list>
#include <string>

/**
 * Lightweight projected row for active home carousel banners on table t_pic.
 */
struct CarouselBannerRow
{
	std::uint64_t picId = 0ULL;
	std::string title;
	std::string imgKey;
	std::uint32_t seq = 0U;
};

/**
 * Read-only data access object for active home carousel banners on table t_pic.
 */
class CarouselDAO : public BaseDAO
{
public:
	// Query enabled and currently effective carousel banners for an enterprise and client type,
	// ordered by seq ASC, pic_id ASC.
	std::list<CarouselBannerRow> selectActiveByEnterpriseAndType(std::uint64_t enterpriseId, std::int32_t type);
};

#endif // HOME_CAROUSEL_DAO_H
