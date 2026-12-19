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
#include "DriverBankDAO.h"
#include "DriverBankMapper.h"

std::list<PtrDriverBankDO> DriverBankDAO::selectNameList(uint64_t driverId, uint64_t enterpriseId)
{
	SqlParams params;
	// Explicit column list, no SELECT *; default card is ordered first
	std::string sql =
		"SELECT b.bank_id, b.bank_name FROM t_driver_bank b "
		"JOIN t_driver d ON d.driver_id = b.driver_id "
		"WHERE b.driver_id = ? AND b.deleted_flag = 0 AND d.deleted_flag = 0 AND d.enterprise_id = ? "
		"ORDER BY b.default_flag DESC, b.bank_id";
	SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	return sqlSession->executeQuery<PtrDriverBankDO>(sql, DriverBankMapper(), params);
}
