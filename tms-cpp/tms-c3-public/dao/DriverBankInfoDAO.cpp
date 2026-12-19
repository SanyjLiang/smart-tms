/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:26:52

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
#include "DriverBankInfoDAO.h"
#include "DriverBankInfoMapper.h"

std::list<DriverBankDO> DriverBankInfoDAO::selectByDriverId(const string& driverId)
{
	string sql = "SELECT bank_id, bank_name, bank_type, bank_branch_name, bank_account, account_name, default_flag FROM t_driver_bank WHERE `driver_id` = ? AND deleted_flag = 0";		// 为什么要加 ? 暂时不知道
	return sqlSession->executeQuery<DriverBankDO>(sql, DriverBankInfoMapper(), "%s", driverId);
}

//uint64_t DriverBankInfoDAO::count(const DriverBankInfoQuery::Wrapper& query)
//{
//	SqlParams params;
//	string sql = "SELECT COUNT(*) FROM sample ";
//	// 构建查询条件
//	sql += queryConditionBuilder(query, params);
//	// 执行查询
//	return sqlSession->executeQueryNumerical(sql, params);
//}
