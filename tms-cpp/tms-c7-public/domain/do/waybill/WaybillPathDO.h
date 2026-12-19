#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/25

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
#include "../DoInclude.h"
#include <cstdint>

class WaybillPathDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::uint64_t, waybillPathId, WaybillPathId);
    MYSQL_SYNTHESIZE(std::string, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::int32_t, type, Type);
    MYSQL_SYNTHESIZE(std::string, province, Province);
    MYSQL_SYNTHESIZE(std::string, provinceName, ProvinceName);
    MYSQL_SYNTHESIZE(std::string, city, City);
    MYSQL_SYNTHESIZE(std::string, cityName, CityName);
    MYSQL_SYNTHESIZE(std::string, district, District);
    MYSQL_SYNTHESIZE(std::string, districtName, DistrictName);
    MYSQL_SYNTHESIZE(std::string, address, Address);
    MYSQL_SYNTHESIZE(std::string, contactName, ContactName);
    MYSQL_SYNTHESIZE(std::string, contactPhone, ContactPhone);
    MYSQL_SYNTHESIZE(std::string, longitude, Longitude);
    MYSQL_SYNTHESIZE(std::string, latitude, Latitude);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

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
        MYSQL_ADD_FIELD_NULLABLE("longitude", "s", longitude, true);
        MYSQL_ADD_FIELD_NULLABLE("latitude", "s", latitude, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    WaybillPathDO(WaybillPathDO&&) = delete;
    WaybillPathDO& operator=(WaybillPathDO&&) = delete;
};

using PtrWaybillPathDO = std::shared_ptr<WaybillPathDO>;
