#pragma once
#ifndef _WAYBILL_PATH_DO_H_
#define _WAYBILL_PATH_DO_H_
#include "DoInclude.h"
#include <cstdint>


class WaybillPathDO : public BaseDO
{
	// 主键ID
	MYSQL_SYNTHESIZE(uint64_t, waybillPathId, WaybillPathId);
	// 运单ID(varchar)
	MYSQL_SYNTHESIZE(string, waybillId, WaybillId);
	// 运输路线类型 1装货点 2卸货点
	MYSQL_SYNTHESIZE(int32_t, type, Type);
	// 省份
	MYSQL_SYNTHESIZE(string, province, Province);
	// 省份名称
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// 市
	MYSQL_SYNTHESIZE(string, city, City);
	// 城市名称
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// 区县
	MYSQL_SYNTHESIZE(string, district, District);
	// 区县名称
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// 详细地址
	MYSQL_SYNTHESIZE(string, address, Address);
	// 联系人
	MYSQL_SYNTHESIZE(string, contactName, ContactName);
	// 联系电话
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	// 经度
	MYSQL_SYNTHESIZE(double, longitude, Longitude);
	// 纬度
	MYSQL_SYNTHESIZE(double, latitude, Latitude);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	WaybillPathDO() : BaseDO("t_waybill_path")
	{
		MYSQL_ADD_FIELD_PK("waybill_path_id", "ull", waybillPathId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "s", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, false);
		MYSQL_ADD_FIELD_NULLABLE("province", "s", province, false);
		MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, false);
		MYSQL_ADD_FIELD_NULLABLE("city", "s", city, false);
		MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, false);
		MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("contact_name", "s", contactName, true);
		MYSQL_ADD_FIELD_NULLABLE("contact_phone", "s", contactPhone, true);
		MYSQL_ADD_FIELD_NULLABLE("longitude", "d", longitude, true);
		MYSQL_ADD_FIELD_NULLABLE("latitude", "d", latitude, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

typedef std::shared_ptr<WaybillPathDO> PtrWaybillPathDO;

#endif // !_WAYBILL_PATH_DO_H_

