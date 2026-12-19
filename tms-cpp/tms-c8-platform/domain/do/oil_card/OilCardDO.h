#pragma once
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
#ifndef _OIL_CARD_DO_
#define _OIL_CARD_DO_

#include "../DoInclude.h"
#include <memory>

/**
 * Data object of table t_oil_card.
 */
class OilCardDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardId, MasterOilCardId);
	MYSQL_SYNTHESIZE(double, balance, Balance);
	MYSQL_SYNTHESIZE(double, preRechargeAmount, PreRechargeAmount);
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
public:
	OilCardDO() : BaseDO("t_oil_card")
	{
		MYSQL_ADD_FIELD_PK("oil_card_id", "ull", oilCardId);
		MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, true);
		MYSQL_ADD_FIELD("master_oil_card_id", "ull", masterOilCardId);
		MYSQL_ADD_FIELD("balance", "d", balance);
		MYSQL_ADD_FIELD("pre_recharge_amount", "d", preRechargeAmount);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
	}
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif // !_OIL_CARD_DO_
