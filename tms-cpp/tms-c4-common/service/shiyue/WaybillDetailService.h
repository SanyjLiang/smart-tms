#pragma once
#ifndef _WAYBILL_DETAIL_SERVICE_
#define _WAYBILL_DETAIL_SERVICE_

#include "domain/dto/WaybillSummaryDTO.h"

class WaybillDetailService
{
public:
    WaybillSummaryDTO::Wrapper getByWaybillId(std::uint64_t waybillId);
};

#endif // !_WAYBILL_DETAIL_SERVICE_
