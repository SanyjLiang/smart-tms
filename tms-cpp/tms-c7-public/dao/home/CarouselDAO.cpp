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
#include "CarouselDAO.h"
#include "CarouselMapper.h"
#include "../selection/SelectionDaoUtil.h"

std::list<CarouselBannerRow> CarouselDAO::selectActiveByEnterpriseAndType(
	std::uint64_t enterpriseId, std::int32_t type)
{
	if (enterpriseId == 0ULL || type <= 0) {
		return {};
	}
	const std::string sql =
		"SELECT pic_id, title, img_key, seq "
		"FROM t_pic "
		"WHERE enterprise_id = ? "
		"AND type = ? "
		"AND enable_flag = 1 "
		"AND start_time <= CURRENT_TIMESTAMP "
		"AND end_time >= CURRENT_TIMESTAMP "
		"ORDER BY seq ASC, pic_id ASC";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, enterpriseId);
	SQLPARAMS_PUSH(params, "i", std::int32_t, type);
	return selection_dao_util::executeQueryList<CarouselBannerRow>(
		sqlSession, sql, CarouselMapper(), params);
}
