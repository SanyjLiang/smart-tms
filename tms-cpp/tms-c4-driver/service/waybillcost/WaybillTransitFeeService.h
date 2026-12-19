#pragma once
#ifndef _WAYBILL_TRANSIT_FEE_SERVICE_
#define _WAYBILL_TRANSIT_FEE_SERVICE_

#include "domain/query/WaybillTransitFeeDetailQuery.h"
#include "domain/vo/GetWaybillTransitFeeDetailVO.h"

class WaybillTransitFeeService
{
public:
    GetWaybillTransitFeeDetailVO::Wrapper getDetail(
        const WaybillTransitFeeDetailQuery::Wrapper& query);
};

#endif // !_WAYBILL_TRANSIT_FEE_SERVICE_