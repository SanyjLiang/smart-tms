#pragma once
#ifndef _WAYBILL_VOUCHER_MAPPER_
#define _WAYBILL_VOUCHER_MAPPER_
#include "Mapper.h"
#include "../../domain/do/feng/WaybillVoucherLoadDO.h"
#include "../../domain/do/feng/WaybillDOLoad.h"
class WaybillVoucherMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
    PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillVoucherDO>();
        data->setWaybillId(resultSet->getInt64("waybill_id"));
        data->setType(resultSet->getInt("type"));
        data->setAttachment(resultSet->getString("attachment"));
        data->setSceneAttachment(resultSet->getString("scene_attachment"));
        data->setPoundListAttachment(resultSet->getString("pound_list_attachment"));
        data->setLocation(resultSet->getString("location"));
        data->setLongitude(resultSet->getDouble("longitude"));
        data->setLatitude(resultSet->getDouble("latitude"));
        data->setCreateTime(resultSet->getString("create_time"));
        return data;
    }
};
class WaybillVoucherLiteMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
    PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillVoucherDO>();
        data->setWaybillId(resultSet->getInt64("waybill_id"));
        data->setType(resultSet->getInt("type"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setAttachment(resultSet->getString("attachment"));
        data->setSceneAttachment(resultSet->getString("scene_attachment"));
        return data;
    }
};

class WaybillMapper : public Mapper<PtrWaybillDO>
{
public:
    PtrWaybillDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillDO>();
        data->setWaybillId(resultSet->getInt64("waybill_id"));
        data->setLoadPoundListQuantity(resultSet->getDouble("load_pound_list_quantity"));
        data->setUnloadPoundListQuantity(resultSet->getDouble("unload_pound_list_quantity"));
        data->setLoadTime(resultSet->getString("load_time"));
        data->setUnloadTime(resultSet->getString("unload_time"));
        return data;
    }
};
#endif // !_WAYBILL_VOUCHER_MAPPER_
