#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:21:55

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
#ifndef _DRIVERBANKINFO_MAPPER_
#define _DRIVERBANKINFO_MAPPER_

#include "Mapper.h"
#include "domain/do/DriverBankDO.h"

class DriverBankInfoMapper : public Mapper<DriverBankDO>
{
public:
	DriverBankDO mapper(ResultSet* resultSet) const override
	{
		//std::list<DriverBankDO> list;
		DriverBankDO data;
		data.setBankId(resultSet->getUInt64(1));   // bank_id
		data.setBankName(resultSet->getString(2));   // bank_name
		data.setBankType(resultSet->getString(3));   // bank_type
		data.setBankBranchName(resultSet->getString(4));   // bank_branch_name
		data.setBankAccount(resultSet->getString(5));   // bank_account
		data.setAccountName(resultSet->getString(6));   // account_name
		data.setDefaultFlag(resultSet->getInt(7));      // default_flag
		return data;	// 返回 用户名+银行卡号
	}
};


#endif // !_DRIVERBANKINFO_MAPPER_