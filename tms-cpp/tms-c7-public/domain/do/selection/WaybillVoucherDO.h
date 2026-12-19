#pragma once

#ifndef _WAYBILL_VOUCHER_DO_H_
#define _WAYBILL_VOUCHER_DO_H_

#include "../DoInclude.h"
#include <cstdint>

class WaybillVoucherDO : public BaseDO
{
   
    MYSQL_SYNTHESIZE(uint64_t, waybillVoucherId, WaybillVoucherId);
   
    MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
    
    MYSQL_SYNTHESIZE(int32_t, type, Type);
    
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
   
    MYSQL_SYNTHESIZE(std::string, sceneAttachment, SceneAttachment);
    
    MYSQL_SYNTHESIZE(std::string, poundListAttachment, PoundListAttachment);
   
    MYSQL_SYNTHESIZE(std::string, location, Location);
    
    MYSQL_SYNTHESIZE(double, longitude, Longitude);
   
    MYSQL_SYNTHESIZE(double, latitude, Latitude);
    
    MYSQL_SYNTHESIZE(std::string, adcode, Adcode);
  
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
   
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    
    MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
    
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    WaybillVoucherDO() : BaseDO("t_waybill_voucher")
    {
        MYSQL_ADD_FIELD_PK("waybill_voucher_id", "ull", waybillVoucherId);
        MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
        MYSQL_ADD_FIELD_NULLABLE("type", "i", type, true);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD_NULLABLE("scene_attachment", "s", sceneAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("pound_list_attachment", "s", poundListAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("location", "s", location, true);
        MYSQL_ADD_FIELD_NULLABLE("longitude", "d", longitude, true);
        MYSQL_ADD_FIELD_NULLABLE("latitude", "d", latitude, true);
        MYSQL_ADD_FIELD_NULLABLE("adcode", "s", adcode, true);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, true);
    }
};

typedef std::shared_ptr<WaybillVoucherDO> PtrWaybillVoucherDO;

#endif 