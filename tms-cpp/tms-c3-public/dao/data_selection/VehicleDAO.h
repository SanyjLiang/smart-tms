/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 10:00:00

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
#ifndef _VEHICLE_DAO_
#define _VEHICLE_DAO_
#include "BaseDAO.h"
#include "domain/do/VehicleDO.h"
#include "domain/query/data_selection/VehicleQuery.h"

// t_vehicle 的查询 DAO
class VehicleDAO : public BaseDAO
{
private:
	// count 和 selectWithPage 共用的条件
	std::string queryConditionBuilder(const VehicleQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params);
public:
	// 条件命中的总行数
	uint64_t count(const VehicleQuery::Wrapper& query, int64_t enterpriseId);
	// 取一页数据
	std::list<VehicleDO> selectWithPage(const VehicleQuery::Wrapper& query, int64_t enterpriseId);
	// 按主键取单条
	PtrVehicleDO selectById(int64_t vehicleId);
};

#endif // !_VEHICLE_DAO_
