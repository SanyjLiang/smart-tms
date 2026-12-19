#pragma once
#ifndef _WAYBILL_DETAIL_DAO_
#define _WAYBILL_DETAIL_DAO_

#include "BaseDAO.h"
#include "domain/dto/WaybillSummaryDTO.h"
#include "domain/do/shiyue/WaybillDetailDO.h"

class WaybillDetailDAO : public BaseDAO
{
public:
    WaybillSummaryDTO::Wrapper selectByWaybillId(std::uint64_t waybillId);
    std::list<PtrWaybillGoodsDO> selectGoodsByWaybillId(std::int64_t waybillId);
    std::list<PtrWaybillPathDO> selectPathsByWaybillId(std::int64_t waybillId);
};

#endif // !_WAYBILL_DETAIL_DAO_
