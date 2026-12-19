#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
 @Date: 2026/11/25 16:38:39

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
#ifndef _WAYBILL_PATH_DO_H_
#define _WAYBILL_PATH_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * WaybillPath data object, mapped to table t_waybill_path.
 */
class WaybillPathDO : public BaseDO
{
	// Primary key, Waybill path id
	MYSQL_SYNTHESIZE(int64_t, waybillPathId, WaybillPathId);
	// Waybill id
	MYSQL_SYNTHESIZE(string, waybillId, WaybillId);
	// Type
	MYSQL_SYNTHESIZE(int, type, Type);
	// Province
	MYSQL_SYNTHESIZE(string, province, Province);
	// Province name
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// City
	MYSQL_SYNTHESIZE(string, city, City);
	// City name
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// District
	MYSQL_SYNTHESIZE(string, district, District);
	// District name
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// Address
	MYSQL_SYNTHESIZE(string, address, Address);
	// Contact name
	MYSQL_SYNTHESIZE(string, contactName, ContactName);
	// Contact phone
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	// Longitude
	MYSQL_SYNTHESIZE(double, longitude, Longitude);
	// Latitude
	MYSQL_SYNTHESIZE(double, latitude, Latitude);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	WaybillPathDO() : BaseDO("t_waybill_path")
	{
		MYSQL_ADD_FIELD_PK("waybill_path_id", "ll", waybillPathId);
		MYSQL_ADD_FIELD("waybill_id", "s", waybillId);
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
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<WaybillPathDO> PtrWaybillPathDO;

#endif // !_WAYBILL_PATH_DO_H_
