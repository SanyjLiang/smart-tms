#pragma once
#ifndef _FLEET_DO_
#define _FLEET_DO_

#include "DoInclude.h"
#include <cstdint>

class FleetDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
    MYSQL_SYNTHESIZE(std::string, fleetName, FleetName);
    MYSQL_SYNTHESIZE(std::string, captainName, CaptainName);
    MYSQL_SYNTHESIZE(std::string, captainPhone, CaptainPhone);
    MYSQL_SYNTHESIZE(std::string, captainIdCard, CaptainIdCard);
    MYSQL_SYNTHESIZE(std::string, captainIdCardFrontPic, CaptainIdCardFrontPic);
    MYSQL_SYNTHESIZE(std::string, captainIdCardBackPic, CaptainIdCardBackPic);
    MYSQL_SYNTHESIZE(std::string, province, Province);
    MYSQL_SYNTHESIZE(std::string, provinceName, ProvinceName);
    MYSQL_SYNTHESIZE(std::string, city, City);
    MYSQL_SYNTHESIZE(std::string, cityName, CityName);
    MYSQL_SYNTHESIZE(std::string, district, District);
    MYSQL_SYNTHESIZE(std::string, districtName, DistrictName);
    MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    FleetDO() : BaseDO("t_fleet") {
        MYSQL_ADD_FIELD_PK("fleet_id", "ull", fleetId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD_NULLABLE("shorthand_code", "s", shorthandCode, true);
        MYSQL_ADD_FIELD("fleet_name", "s", fleetName);
        MYSQL_ADD_FIELD_NULLABLE("captain_name", "s", captainName, true);
        MYSQL_ADD_FIELD_NULLABLE("captain_phone", "s", captainPhone, true);
        MYSQL_ADD_FIELD_NULLABLE("captain_id_card", "s", captainIdCard, true);
        MYSQL_ADD_FIELD_NULLABLE("captain_id_card_front_pic", "s", captainIdCardFrontPic, true);
        MYSQL_ADD_FIELD_NULLABLE("captain_id_card_back_pic", "s", captainIdCardBackPic, true);
        MYSQL_ADD_FIELD_NULLABLE("province", "s", province, true);
        MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, true);
        MYSQL_ADD_FIELD_NULLABLE("city", "s", city, true);
        MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, true);
        MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
        MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ull", updateUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("update_user_name", "s", updateUserName, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<FleetDO> PtrFleetDO;

#endif // !_FLEET_DO_
