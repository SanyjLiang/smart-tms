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
#include "OilCardDAO.h"
#include "OilCardMapper.h"

std::list<PtrOilCardDO> OilCardDAO::selectNameList(uint64_t driverId, uint64_t enterpriseId)
{
	SqlParams params;
	// Explicit column list, no SELECT *; only valid cards are returned
	std::string sql =
		"SELECT oil_card_id, oil_card_no FROM t_oil_card "
		"WHERE use_driver_id = ? AND deleted_flag = 0 AND disabled_flag = 0";
	SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
	if (enterpriseId > 0)
	{
		sql += " AND enterprise_id = ?";
		SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	}
	sql += " ORDER BY oil_card_id";
	return sqlSession->executeQuery<PtrOilCardDO>(sql, OilCardMapper(), params);
}
