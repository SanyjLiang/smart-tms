#pragma once
#ifndef _WAYBILL_COST_SERVICE_H_
#define _WAYBILL_COST_SERVICE_H_

#include <cstdint>

#include "domain/dto/waybill/WaybillCostSummaryDTO.h"
#include "domain/dto/waybill/WaybillCostUpdateDTO.h"
#include "domain/dto/waybill/WaybillCostResultDTO.h"

class WaybillCostService
{
public:
	WaybillCostSummaryDTO::Wrapper queryCost(uint64_t waybillId, int64_t enterpriseId);

	WaybillCostResultDTO::Wrapper modifyCosts(const WaybillCostUpdateDTO::Wrapper& dto,
		int64_t enterpriseId);
};

#endif // !_WAYBILL_COST_SERVICE_H_
