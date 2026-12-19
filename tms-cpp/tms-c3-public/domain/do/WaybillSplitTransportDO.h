
#ifndef _WAYBILL_SPLIT_TRANSPORT_DO_H_
#define _WAYBILL_SPLIT_TRANSPORT_DO_H_
#include "DoInclude.h"
#include <cstdint>


class WaybillSplitTransportDO : public BaseDO
{
	// 主键ID
	MYSQL_SYNTHESIZE(uint64_t, splitTransportId, SplitTransportId);
	// 运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 司机ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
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
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	WaybillSplitTransportDO() : BaseDO("t_waybill_split_transport")
	{
		MYSQL_ADD_FIELD_PK("split_transport_id", "ull", splitTransportId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ull", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("province", "s", province, false);
		MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, false);
		MYSQL_ADD_FIELD_NULLABLE("city", "s", city, false);
		MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, false);
		MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

typedef std::shared_ptr<WaybillSplitTransportDO> PtrWaybillSplitTransportDO;

#endif // !_WAYBILL_SPLIT_TRANSPORT_DO_H_
