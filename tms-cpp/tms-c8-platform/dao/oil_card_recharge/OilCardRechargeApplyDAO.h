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
#ifndef _OIL_CARD_RECHARGE_APPLY_DAO_
#define _OIL_CARD_RECHARGE_APPLY_DAO_
#include "BaseDAO.h"
#include "domain/do/oil_card_recharge/OilCardRechargeApplyDO.h"

/**
 * Data access of table t_waybill_oil_card_recharge_apply.
 */
class OilCardRechargeApplyDAO : public BaseDAO
{
public:
	/**
	 * Count the valid recharge applications of one waybill, it is used to avoid
	 * submitting the same waybill twice.
	 */
	uint64_t countByWaybillId(uint64_t waybillId);
};
#endif // !_OIL_CARD_RECHARGE_APPLY_DAO_
