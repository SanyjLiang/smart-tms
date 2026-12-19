/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:35:00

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
#include "PicDAO.h"
#include "PicMapper.h"

#include <string>

namespace
{
	// Explicit column list, never use select *
	constexpr const char* PIC_COLUMNS =
		"pic_id, type, title, img_key, enable_flag, seq, start_time, end_time, create_time ";
}

std::list<PtrPicDO> PicDAO::selectEnabledByType(int32_t type)
{
	const std::string sql =
		"SELECT " + std::string(PIC_COLUMNS) +
		"FROM t_pic "
		"WHERE enable_flag = 1 AND type = ? "
		"AND start_time <= NOW() AND end_time >= NOW() "
		"ORDER BY seq ASC, pic_id ASC";

	SqlParams params;
	SQLPARAMS_PUSH(params, "i", int32_t, type);
	return sqlSession->executeQuery<PtrPicDO>(sql, PicMapper(), params);
}
