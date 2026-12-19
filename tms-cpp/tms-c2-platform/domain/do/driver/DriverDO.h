#pragma once

#ifndef _DRIVER_DO_
#define _DRIVER_DO_

#include "../DoInclude.h"

/**
 * Driver table DO, one DO maps to one table.
 */
class DriverDO : public BaseDO
{
	MYSQL_SYNTHESIZE(long long , driverId , DriverId);
	MYSQL_SYNTHESIZE(long long , enterpriseId , EnterpriseId);
	MYSQL_SYNTHESIZE(string , driverName , DriverName);
	MYSQL_SYNTHESIZE(string , telephone , Telephone);
	MYSQL_SYNTHESIZE(int , businessMode , BusinessMode);
	MYSQL_SYNTHESIZE(string , shorthandCode , ShorthandCode);
	MYSQL_SYNTHESIZE(string , vehicleClass , VehicleClass);
	MYSQL_SYNTHESIZE(long long , managerId , ManagerId);
	MYSQL_SYNTHESIZE(string , remark , Remark);
	MYSQL_SYNTHESIZE(int , status , Status);
	MYSQL_SYNTHESIZE(int , auditStatus , AuditStatus);
	MYSQL_SYNTHESIZE(string , auditRemark , AuditRemark);
	MYSQL_SYNTHESIZE(int , deletedFlag , DeletedFlag);
	MYSQL_SYNTHESIZE(long long , createUserId , CreateUserId);
	MYSQL_SYNTHESIZE(long long , updateUserId , UpdateUserId);
	MYSQL_SYNTHESIZE(string , createTime , CreateTime);
	MYSQL_SYNTHESIZE(string , updateTime , UpdateTime);

public:
	DriverDO() : BaseDO("t_driver")
	{
		MYSQL_ADD_FIELD_PK("driver_id" , "ll" , driverId);
		MYSQL_ADD_FIELD("enterprise_id" , "ll" , enterpriseId);
		MYSQL_ADD_FIELD("driver_name" , "s" , driverName);
		MYSQL_ADD_FIELD("telephone" , "s" , telephone);
		MYSQL_ADD_FIELD("business_mode" , "i" , businessMode);
		MYSQL_ADD_FIELD("shorthand_code" , "s" , shorthandCode);
		MYSQL_ADD_FIELD("vehicle_class" , "s" , vehicleClass);
		MYSQL_ADD_FIELD("manager_id" , "ll" , managerId);
		MYSQL_ADD_FIELD("remark" , "s" , remark);
		MYSQL_ADD_FIELD("status" , "i" , status);
		MYSQL_ADD_FIELD("audit_status" , "i" , auditStatus);
		MYSQL_ADD_FIELD("audit_remark" , "s" , auditRemark);
		MYSQL_ADD_FIELD("deleted_flag" , "i" , deletedFlag);
		MYSQL_ADD_FIELD("create_user_id" , "ll" , createUserId);
		MYSQL_ADD_FIELD("update_user_id" , "ll" , updateUserId);
		MYSQL_ADD_FIELD("create_time" , "s" , createTime);
		MYSQL_ADD_FIELD("update_time" , "s" , updateTime);
	}
};

typedef std::shared_ptr<DriverDO> PtrDriverDO;

#endif // !_DRIVER_DO_
