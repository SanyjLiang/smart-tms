#pragma once
#ifndef _OIL_CARD_RECHARGE_MAPPER_
#define _OIL_CARD_RECHARGE_MAPPER_

#include "Mapper.h"
#include "../../domain/do/LingFei/WaybillOilCardRechargeApplyDO.h"

class OilCardRechargeMapper
    : public Mapper<PtrWaybillOilCardRechargeApplyDO>
{
public:
    PtrWaybillOilCardRechargeApplyDO mapper(ResultSet* rs) const override
    {
        auto data = std::make_shared<WaybillOilCardRechargeApplyDO>();

        data->setRechargeApplyId(rs->getInt64(1));
        data->setRechargeApplyNo(rs->getString(2));
        data->setOrderType(rs->getInt(3));
        data->setEnterpriseId(rs->getInt64(4));
        data->setOilCardId(rs->getInt64(5));
        data->setOilCardNo(rs->getString(6));
        data->setWaybillId(rs->getInt64(7));
        data->setDriverId(rs->getInt64(8));
        data->setVehicleId(rs->getInt64(9));
        data->setAmount(rs->getDouble(10));
        data->setRemark(rs->getString(11));
        data->setAuditStatus(rs->getInt(12));
        data->setCreateUserId(rs->getInt64(13));
        data->setCreateTime(rs->getString(14));
        data->setUpdateTime(rs->getString(15));

        return data;
    }
};

#endif // !_OIL_CARD_RECHARGE_MAPPER_
