#pragma once
#ifndef _WAYBILL_DO_
#define _WAYBILL_DO_
#include "../DoInclude.h"

class WaybillDO : public BaseDO {
public:
    MYSQL_SYNTHESIZE(int, waybill_id, WaybillId);
    MYSQL_SYNTHESIZE(double, load_pound_list_quantity, LoadPoundListQuantity);
    MYSQL_SYNTHESIZE(double, unload_pound_list_quantity, UnloadPoundListQuantity);
    MYSQL_SYNTHESIZE(std::string, load_time, LoadTime);
    MYSQL_SYNTHESIZE(std::string, unload_time, UnloadTime);

public:
    WaybillDO() : BaseDO("t_waybill")
    {
        MYSQL_ADD_FIELD_PK("waybill_id", "d", waybill_id);
        MYSQL_ADD_FIELD("load_pound_list_quantity", "d", load_pound_list_quantity);
        MYSQL_ADD_FIELD("unload_pound_list_quantity", "d", unload_pound_list_quantity);
        MYSQL_ADD_FIELD("load_time", "s", load_time);
        MYSQL_ADD_FIELD("unload_time", "s", unload_time);
    }
};

typedef std::shared_ptr<WaybillDO> PtrWaybillDO;

#endif
