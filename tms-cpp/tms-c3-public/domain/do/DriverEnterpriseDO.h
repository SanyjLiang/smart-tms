#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:51:41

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
#ifndef _DRIVERENTERPRISE_DO_
#define _DRIVERENTERPRISE_DO_
#include "DoInclude.h"

#include <cstdint>
/**
 * t_driver_enterprise数据库实体类
 */
class DriverEnterpriseDO : public BaseDO {
	// ---------- 主键与关联 ----------
	MYSQL_SYNTHESIZE(uint64_t, driverEnterpriseId, DriverEnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);

	// ---------- 业务字段 ----------
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);

	// ---------- 时间字段 ----------
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	DriverEnterpriseDO() : BaseDO("t_driver_enterprise") {
		MYSQL_ADD_FIELD_PK("driver_enterprise_id", "ull", driverEnterpriseId);

		// ---------- 关联字段 ----------
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);

		// ---------- 业务字段 ----------
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);

		// ---------- 时间字段 ----------
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<DriverEnterpriseDO> PtrDriverEnterpriseDO;
#endif // !_DRIVERENTERPRISE_DO_