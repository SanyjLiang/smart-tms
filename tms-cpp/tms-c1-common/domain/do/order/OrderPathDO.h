#ifndef _ORDER_PATH_DO_
#define _ORDER_PATH_DO_
#include "../DoInclude.h"

/**
 * 订单线路明细 数据对象（t_order_path）
 */
class OrderPathDO : public BaseDO
{
    // 主键ID
    MYSQL_SYNTHESIZE(int64_t, orderPathId, OrderPathId);
    // 订单ID varchar(100)
    MYSQL_SYNTHESIZE(string, orderId, OrderId);
    // 运输路线类型（10提箱 / 20装货 / 30卸货 / 40还箱）
    MYSQL_SYNTHESIZE(int, type, Type);
    // 省份编码
    MYSQL_SYNTHESIZE(string, province, Province);
    // 省份名称
    MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
    // 市编码
    MYSQL_SYNTHESIZE(string, city, City);
    // 城市名称
    MYSQL_SYNTHESIZE(string, cityName, CityName);
    // 区县编码（可空）
    MYSQL_SYNTHESIZE(string, district, District);
    // 区县名称（可空）
    MYSQL_SYNTHESIZE(string, districtName, DistrictName);
    // 详细地址（可空）
    MYSQL_SYNTHESIZE(string, address, Address);
    // 联系人（可空）
    MYSQL_SYNTHESIZE(string, contactName, ContactName);
    // 联系电话（可空）
    MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
    // 经度（可空）
    MYSQL_SYNTHESIZE(double, longitude, Longitude);
    // 纬度（可空）
    MYSQL_SYNTHESIZE(double, latitude, Latitude);
    // 更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    OrderPathDO() : BaseDO("t_order_path")
    {
        MYSQL_ADD_FIELD_PK("order_path_id", "ll", orderPathId);
        MYSQL_ADD_FIELD_NULLABLE("order_id", "s", orderId, false);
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

typedef std::shared_ptr<OrderPathDO> PtrOrderPathDO;
#endif