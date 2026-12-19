#pragma once
#ifndef _WAYBILL_PATH_DO_
#define _WAYBILL_PATH_DO_
#include "../DoInclude.h"
#include <cstdint>

/**
 * 运单地点信息（表 t_waybill_path,存储了装卸货记录）
 */
class WaybillPathDO : public BaseDO
{
	//表 t_waybill_path主键
	MYSQL_SYNTHESIZE(int64_t, waybillPathId, WaybillPathId);
	//运单id (类型为字符串)
	MYSQL_SYNTHESIZE(string, waybillId, WaybillId);
	//类型：1-提箱 2-装货 3-卸货 4-还箱
	MYSQL_SYNTHESIZE(int, type, Type);
	//省份编号
	MYSQL_SYNTHESIZE(string, province, Province);
	//省份名称
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	//城市编号
	MYSQL_SYNTHESIZE(string, city, City);
	//城市名称
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	//区县编号
	MYSQL_SYNTHESIZE(string, district, District);
	//区县名称
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	//详细地址
	MYSQL_SYNTHESIZE(string, address, Address);
	//联系人
	MYSQL_SYNTHESIZE(string, contactName, ContactName);
	//联系电话
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	//纬度
	MYSQL_SYNTHESIZE(double, longitude, Longitude);
	//经度
	MYSQL_SYNTHESIZE(double, latitude, Latitude);
	//更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	//创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	WaybillPathDO() : BaseDO("t_waybill_path")
	{
		MYSQL_ADD_FIELD_PK("waybill_path_id", "ll", waybillPathId);
		MYSQL_ADD_FIELD("waybill_id", "s", waybillId);//字符串          
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("province", "s", province);
		MYSQL_ADD_FIELD("province_name", "s", provinceName);
		MYSQL_ADD_FIELD("city", "s", city);
		MYSQL_ADD_FIELD("city_name", "s", cityName);
		MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("contact_name", "s", contactName, true);
		MYSQL_ADD_FIELD_NULLABLE("contact_phone", "s", contactPhone, true);
		MYSQL_ADD_FIELD_NULLABLE("longitude", "d", longitude, true);
		MYSQL_ADD_FIELD_NULLABLE("latitude", "d", latitude, true);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

typedef std::shared_ptr<WaybillPathDO> PtrWaybillPathDO;
#endif // !_WAYBILL_PATH_DO_

