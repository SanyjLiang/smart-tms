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
#include "OilCardDAO.h"
#include "OilCardMapper.h"

std::list<OilCardDO> OilCardDAO::selectByDriverId(int64_t driverId, int64_t enterpriseId)
{
	SqlParams params;
	// 持卡人是这个司机、未停用、未删除；enterpriseId 大于 0 时才加企业条件
	string sql = "SELECT c.oil_card_id,c.oil_card_no FROM t_oil_card c"
		" WHERE c.use_driver_id=?"
		" AND c.disabled_flag=0 AND c.deleted_flag=0";
	SQLPARAMS_PUSH(params, "ll", int64_t, driverId);
	if (enterpriseId > 0)
	{
		sql += " AND c.enterprise_id=?";
		SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	}
	sql += " ORDER BY c.type ASC, c.oil_card_no ASC";
	return sqlSession->executeQuery<OilCardDO>(sql, OilCardMapper(), params);
}

PtrOilCardDO OilCardDAO::selectById(int64_t oilCardId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, oilCardId);
	string sql = "SELECT c.oil_card_id,c.oil_card_no FROM t_oil_card c"
		" WHERE c.oil_card_id=?";
	return sqlSession->executeQueryOne<PtrOilCardDO>(sql, PtrOilCardMapper(), params);
}
