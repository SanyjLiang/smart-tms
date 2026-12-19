#pragma once
#ifndef _WAYBILL_SERVICE_
#define _WAYBILL_SERVICE_
#include "domain/dto/DuckGraham/waybill/ModifySealNumberDTO.h"
#include "domain/vo/BaseJsonVO.h"

class WaybillService
{
public:
    // Update lead seal number
    bool modifySealNumber(const ModifySealNumberDTO::Wrapper& dto, const PayloadDTO& payload);
};

#endif // !_WAYBILL_SERVICE_
