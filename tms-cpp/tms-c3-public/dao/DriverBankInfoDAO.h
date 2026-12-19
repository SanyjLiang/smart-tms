#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:23:49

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
#ifndef _DRIVERBANKINFO_DAO_
#define _DRIVERBANKINFO_DAO_
#include "BaseDAO.h"
#include "domain/do/DriverBankDO.h"
#include "domain/query/data_selection/DriverBankInfoQuery.h"

class DriverBankInfoDAO : public BaseDAO {
public:
	// 通过 driverId 查询 所有匹配 姓名+银行卡号
	std::list<DriverBankDO> selectByDriverId(const string& driverId);
};
#endif // !_DRIVERBANKINFO_DAO_
