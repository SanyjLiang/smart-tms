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
#include "CarCostTabulationDAO.h"
#include "CarCostTabulationMapper.h"

PtrCarCostTabulationDO CarCostTabulationDAO::selectByModule(int moduleType, uint64_t moduleId)
{
	string sql = "SELECT * FROM `t_car_cost_tabulation` WHERE `module_type` = ? AND `module_id` = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "i", int, moduleType);
	SQLPARAMS_PUSH(params, "ull", uint64_t, moduleId);
	return sqlSession->executeQueryOne<PtrCarCostTabulationDO>(sql, CarCostTabulationMapper(), params);
}

int CarCostTabulationDAO::updateSync(int moduleType, uint64_t moduleId, double amount, uint64_t vehicleId, uint64_t waybillId, uint64_t oilCardId, int auditStatus, const string& updateTime)
{
	string sql = "UPDATE `t_car_cost_tabulation` SET `amount` = ?, `vehicle_id` = ?, `waybill_id` = ?, `oil_card_id` = ?, `audit_status` = ?, `audit_remark` = '', `update_time` = ? WHERE `module_type` = ? AND `module_id` = ?";
	SqlParams params;
	SQLPARAMS_PUSH(params, "d", double, amount);
	SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);
	if (waybillId > 0) {
		SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	} else {
		SQLPARAMS_PUSH(params, "nul", int, 0);
	}
	if (oilCardId > 0) {
		SQLPARAMS_PUSH(params, "ull", uint64_t, oilCardId);
	} else {
		SQLPARAMS_PUSH(params, "nul", int, 0);
	}
	SQLPARAMS_PUSH(params, "i", int, auditStatus);
	SQLPARAMS_PUSH(params, "dt", string, updateTime);
	SQLPARAMS_PUSH(params, "i", int, moduleType);
	SQLPARAMS_PUSH(params, "ull", uint64_t, moduleId);
	return sqlSession->executeUpdate(sql, params);
}
