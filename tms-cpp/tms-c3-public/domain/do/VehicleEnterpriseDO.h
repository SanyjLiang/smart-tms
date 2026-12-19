#pragma once
#ifndef _VEHICLE_ENTERPRISE_DO_H_
#define _VEHICLE_ENTERPRISE_DO_H_
#include "DoInclude.h"

#include <cstdint>
/**
 * 车辆企业关联表数据库实体
 */
class VehicleEnterpriseDO : public BaseDO
{
	// 主键ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleEnterpriseId, VehicleEnterpriseId);
	// 车辆ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 企业ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 经营方式
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	VehicleEnterpriseDO() : BaseDO("t_vehicle_enterprise")
	{
		MYSQL_ADD_FIELD_PK("vehicle_enterprise_id", "ull", vehicleEnterpriseId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<VehicleEnterpriseDO> PtrVehicleEnterpriseDO;
#endif // !_VEHICLE_ENTERPRISE_DO_H_