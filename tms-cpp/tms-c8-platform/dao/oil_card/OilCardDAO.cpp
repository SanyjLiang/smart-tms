/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:31:12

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

PtrOilCardDO OilCardDAO::selectById(uint64_t oilCardId)
{
	string sql = "SELECT oil_card_id, oil_card_no, enterprise_id, master_oil_card_id, balance, "
		"pre_recharge_amount, disabled_flag, deleted_flag "
		"FROM t_oil_card WHERE oil_card_id = ? AND deleted_flag = 0";
	return sqlSession->executeQueryOne<PtrOilCardDO>(sql, OilCardMapper(), "%ull", oilCardId);
}
