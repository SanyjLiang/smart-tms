#pragma once
#ifndef _WAYBILL_COST_DAO_
#define _WAYBILL_COST_DAO_

#include "BaseDAO.h"
#include "../../domain/do/LingFei/WaybillCostDO.h"

class WaybillCostDAO : public BaseDAO
{
public:
    std::list<PtrWaybillCostDO> selectByWaybillId(std::int64_t waybillId);
};

#endif // !_WAYBILL_COST_DAO_
