#pragma once
#ifndef _OIL_CARD_RECHARGE_DAO_
#define _OIL_CARD_RECHARGE_DAO_

#include "BaseDAO.h"
#include "../../domain/do/LingFei/WaybillOilCardRechargeApplyDO.h"

class OilCardRechargeDAO : public BaseDAO
{
public:
    int insertApply(const WaybillOilCardRechargeApplyDO& data)
    {
        return insert(data);
    }

    int updateApply(const WaybillOilCardRechargeApplyDO& data)
    {
        return update(data);
    }

    PtrWaybillOilCardRechargeApplyDO selectById(std::int64_t id);
};

#endif // !_OIL_CARD_RECHARGE_DAO_
