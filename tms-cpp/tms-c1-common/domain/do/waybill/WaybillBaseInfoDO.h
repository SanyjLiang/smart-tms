#pragma once
#include "../DoInclude.h"
#include "domain/do/waybill/WaybillDO.h"
class WaybillBaseInfoDO : public WaybillDO
{
	//订单号,t_waybill表中只有订单id，t_order中存储了订单号
	MYSQL_SYNTHESIZE(string, orderNo, OrderNo);
	//车队名称，t_waybill表中只有车队id，名称在t_fleet
	MYSQL_SYNTHESIZE(string, fleetName, FleetName);
	//司机姓名，t_waybill表中只有司机id，名称在t_driver
	MYSQL_SYNTHESIZE(string, driverName, DriverName);
	//车辆车牌号，t_waybill表中只有车辆id，名称在t_driver
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	
};

typedef std::shared_ptr<WaybillBaseInfoDO> PtrWaybillBaseInfoDO;