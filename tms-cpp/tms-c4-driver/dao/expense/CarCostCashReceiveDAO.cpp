/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/28 15:30:00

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
#include "CarCostCashReceiveDAO.h"
#include "CarCostCashReceiveMapper.h"

PtrCarCostCashReceiveDO CarCostCashReceiveDAO::selectById(uint64_t id)
{
	string sql = "SELECT * FROM `t_car_cost_cash_receive` WHERE `cash_receive_id` = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, id);
	return sqlSession->executeQueryOne<PtrCarCostCashReceiveDO>(sql, CarCostCashReceiveMapper(), params);
}
