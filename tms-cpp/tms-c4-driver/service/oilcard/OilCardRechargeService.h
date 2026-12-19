#pragma once
#ifndef _OIL_CARD_RECHARGE_SERVICE_
#define _OIL_CARD_RECHARGE_SERVICE_

#include "domain/dto/ApplyOilCardRechargeDTO.h"
#include "domain/dto/EditOilCardRechargeDTO.h"
#include "domain/vo/ApplyOilCardRechargeVO.h"
#include "domain/vo/EditOilCardRechargeVO.h"

class OilCardRechargeService
{
public:
    ApplyOilCardRechargeVO::Wrapper apply(
        const ApplyOilCardRechargeDTO::Wrapper& dto);

    EditOilCardRechargeVO::Wrapper edit(
        const EditOilCardRechargeDTO::Wrapper& dto);
};

#endif // !_OIL_CARD_RECHARGE_SERVICE_