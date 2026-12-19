#pragma once
#ifndef _WAYBILL_COST_MAPPER_
#define _WAYBILL_COST_MAPPER_

#include "Mapper.h"
#include "../../domain/do/LingFei/WaybillCostDO.h"

class WaybillCostMapper : public Mapper<PtrWaybillCostDO>
{
public:
    PtrWaybillCostDO mapper(ResultSet* rs) const override
    {
        auto data = std::make_shared<WaybillCostDO>();

        data->setWaybillCostId(rs->getInt64(1));
        data->setWaybillId(rs->getInt64(2));
        data->setCostItemId(rs->getInt64(3));
        data->setCostItemType(rs->getInt(4));
        data->setCostItemCategory(rs->getInt(5));
        data->setCostItemName(rs->getString(6));
        data->setCostAmount(rs->getDouble(7));
        data->setPaidCostAmount(rs->getDouble(8));
        data->setRemark(rs->getString(9));
        data->setCreateTime(rs->getString(10));
        data->setUpdateTime(rs->getString(11));

        return data;
    }
};

#endif // !_WAYBILL_COST_MAPPER_
