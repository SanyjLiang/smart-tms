#pragma once

#ifndef _OIL_CARD_DO_H_
#define _OIL_CARD_DO_H_

#include "../DoInclude.h"
#include <cstdint>


class OilCardDO : public BaseDO
{
    
    MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
    
    MYSQL_SYNTHESIZE(uint64_t, masterOilCardId, MasterOilCardId);
    
    MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
    
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
   
    MYSQL_SYNTHESIZE(int32_t, type, Type);
    
    MYSQL_SYNTHESIZE(int32_t, fuelType, FuelType);
    
    MYSQL_SYNTHESIZE(std::string, brand, Brand);
    
    MYSQL_SYNTHESIZE(std::string, purpose, Purpose);
    
    MYSQL_SYNTHESIZE(uint64_t, receiveUserId, ReceiveUserId);
  
    MYSQL_SYNTHESIZE(uint64_t, useDriverId, UseDriverId);
    
    MYSQL_SYNTHESIZE(uint64_t, useVehicleId, UseVehicleId);
   
    MYSQL_SYNTHESIZE(std::string, useTime, UseTime);
    
    MYSQL_SYNTHESIZE(double, beginBalance, BeginBalance);
    
    MYSQL_SYNTHESIZE(double, balance, Balance);
   
    MYSQL_SYNTHESIZE(double, preDistributionBalance, PreDistributionBalance);
    
    MYSQL_SYNTHESIZE(double, preRechargeAmount, PreRechargeAmount);
    
    MYSQL_SYNTHESIZE(std::string, password, Password);
    
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    
    MYSQL_SYNTHESIZE(int32_t, fixedPointFlag, FixedPointFlag);
    
    MYSQL_SYNTHESIZE(int32_t, disabledFlag, DisabledFlag);
    
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
   
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    OilCardDO() : BaseDO("t_oil_card")
    {
        MYSQL_ADD_FIELD_PK("oil_card_id", "ull", oilCardId);
        MYSQL_ADD_FIELD("master_oil_card_id", "ull", masterOilCardId);
        MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, true);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("fuel_type", "i", fuelType);
        MYSQL_ADD_FIELD_NULLABLE("brand", "s", brand, true);
        MYSQL_ADD_FIELD_NULLABLE("purpose", "s", purpose, true);
        MYSQL_ADD_FIELD_NULLABLE("receive_user_id", "ull", receiveUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("use_driver_id", "ull", useDriverId, true);
        MYSQL_ADD_FIELD_NULLABLE("use_vehicle_id", "ull", useVehicleId, true);
        MYSQL_ADD_FIELD_NULLABLE("use_time", "dt", useTime, true);
        MYSQL_ADD_FIELD("begin_balance", "d", beginBalance);
        MYSQL_ADD_FIELD("balance", "d", balance);
        MYSQL_ADD_FIELD("pre_distribution_balance", "d", preDistributionBalance);
        MYSQL_ADD_FIELD("pre_recharge_amount", "d", preRechargeAmount);
        MYSQL_ADD_FIELD_NULLABLE("password", "s", password, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("fixed_point_flag", "i", fixedPointFlag);
        MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif 
