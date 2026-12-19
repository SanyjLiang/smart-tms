#include "stdafx.h"
#include "WaybillDetailService.h"
#include "dao/shiyue/WaybillDetailDAO.h"

WaybillSummaryDTO::Wrapper WaybillDetailService::getByWaybillId(std::uint64_t waybillId)
{
    return WaybillDetailDAO().selectByWaybillId(waybillId);
}
