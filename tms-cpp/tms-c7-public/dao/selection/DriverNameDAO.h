#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/12/01 21:25:00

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
#ifndef _DRIVER_NAME_DAO_
#define _DRIVER_NAME_DAO_

#include "BaseDAO.h"
#include <cstdint>
#include <list>
#include <string>

/**
 * Lightweight projected row for paginated driver name selection on table t_driver.
 */
struct DriverNameRow
{
	std::uint64_t driverId = 0ULL;
	std::string driverName;
	std::string telephone;
};

/**
 * Read-only data access object for paginated driver name selection on table t_driver.
 */
class DriverNameDAO : public BaseDAO
{
private:
	// 构建统计与分页查询共用的 WHERE 条件与参数绑定。
	std::string buildNameListCondition(
		std::uint64_t enterpriseId, const std::string& driverName, const std::string& telephone, SqlParams& params) const;

public:
	// 统计满足企业归属与可选姓名/手机号条件的在职已审核司机总数。
	std::uint64_t countNameList(std::uint64_t enterpriseId, const std::string& driverName, const std::string& telephone);

	// 分页查询司机 ID、姓名和手机号，按 driver_id 升序排列。
	std::list<DriverNameRow> selectNameListWithPage(
		std::uint64_t enterpriseId, const std::string& driverName, const std::string& telephone,
		std::uint64_t pageIndex, std::uint64_t pageSize);
};

#endif // !_DRIVER_NAME_DAO_
