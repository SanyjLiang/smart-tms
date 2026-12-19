#include "stdafx.h"
#include "OilCardRechargeController.h"

#include "service/oilcard/OilCardRechargeService.h"

ApplyOilCardRechargeJsonVO::Wrapper
OilCardRechargeController::execApply(
    const ApplyOilCardRechargeDTO::Wrapper& dto)
{
    auto vo = ApplyOilCardRechargeJsonVO::createShared();

    if (!dto)
    {
        vo->setStatus(RS_PARAMS_INVALID);
        vo->message = "ÇëÇóÌå²»ÄÜÎª¿Õ";
        return vo;
    }

    auto error = dto->validate();

    if (!error.empty())
    {
        vo->setStatus(RS_PARAMS_INVALID);
        vo->message = error;
        return vo;
    }

    OilCardRechargeService service;
    auto data = service.apply(dto);

    if (!data)
    {
        vo->setStatus(RS_FAIL);
        vo->message = "ÉêÇëÓÍ¿¨³äÖµÊ§°Ü";
        return vo;
    }

    vo->success(data);
    return vo;
}

EditOilCardRechargeJsonVO::Wrapper
OilCardRechargeController::execEdit(
    const EditOilCardRechargeDTO::Wrapper& dto)
{
    auto vo = EditOilCardRechargeJsonVO::createShared();

    if (!dto)
    {
        vo->setStatus(RS_PARAMS_INVALID);
        vo->message = "ÇëÇóÌå²»ÄÜÎª¿Õ";
        return vo;
    }

    auto error = dto->validate();

    if (!error.empty())
    {
        vo->setStatus(RS_PARAMS_INVALID);
        vo->message = error;
        return vo;
    }

    OilCardRechargeService service;
    auto data = service.edit(dto);

    if (!data)
    {
        vo->setStatus(RS_FAIL);
        vo->message = "±à¼­ÓÍ¿¨³äÖµÊ§°Ü";
        return vo;
    }

    vo->success(data);
    return vo;
}