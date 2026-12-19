#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 13:36:00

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
#ifndef _DELETE_VEHICLE_DO_
#define _DELETE_VEHICLE_DO_
#include "../DoInclude.h"

/**
 * Delete vehicle data entity, mapped from t_vehicle.
 * Only the columns used by the delete vehicle business are mapped.
 */
class DeleteVehicleDO : public BaseDO
{
	// vehicle id
	MYSQL_SYNTHESIZE(string, vehicleId, VehicleId);
	// enterprise id
	MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
	// vehicle number (plate number)
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	// vehicle type code
	MYSQL_SYNTHESIZE(string, vehicleType, VehicleType);
	// owner of the vehicle
	MYSQL_SYNTHESIZE(string, owner, Owner);
	// audit status: 1 pending, 2 approved, 3 rejected
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// disabled flag: 0 enabled, 1 disabled
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// deleted flag: 0 normal, 1 deleted (soft delete)
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	DeleteVehicleDO() : BaseDO("t_vehicle")
	{
		MYSQL_ADD_FIELD_PK("vehicle_id", "s", vehicleId);
		MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
		MYSQL_ADD_FIELD("vehicle_number", "s", vehicleNumber);
		MYSQL_ADD_FIELD("vehicle_type", "s", vehicleType);
		MYSQL_ADD_FIELD("owner", "s", owner);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
	}
};

// Smart pointer alias of DeleteVehicleDO
typedef std::shared_ptr<DeleteVehicleDO> PtrDeleteVehicleDO;
#endif // !_DELETE_VEHICLE_DO_
