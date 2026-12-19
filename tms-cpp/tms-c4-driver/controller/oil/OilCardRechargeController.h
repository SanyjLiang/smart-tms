#pragma once
#ifndef _OIL_CARD_RECHARGE_CONTROLLER_H_
#define _OIL_CARD_RECHARGE_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/ApplyOilCardRechargeDTO.h"
#include "domain/dto/EditOilCardRechargeDTO.h"
#include "domain/vo/ApplyOilCardRechargeVO.h"
#include "domain/vo/EditOilCardRechargeVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("oilCardRecharge.tag")

class OilCardRechargeController
    : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(OilCardRechargeController);

public:
    // 3.1 申请油卡充值接口描述
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("oilCardRecharge.apply.summary"),
        applyOilCardRecharge,
        ApplyOilCardRechargeJsonVO::Wrapper,
        API_TAG
    );

    // 3.2 申请油卡充值接口处理
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST,
        "/oil-card-recharge/apply",
        applyOilCardRecharge,
        BODY_DTO(ApplyOilCardRechargeDTO::Wrapper, dto),
        execApply(dto)
    );

    // 3.1 编辑油卡充值接口描述
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("oilCardRecharge.edit.summary"),
        editOilCardRecharge,
        EditOilCardRechargeJsonVO::Wrapper,
        API_TAG
    );

    // 3.2 编辑油卡充值接口处理
    API_HANDLER_ENDPOINT_AUTH(
        API_M_PUT,
        "/oil-card-recharge/edit",
        editOilCardRecharge,
        BODY_DTO(EditOilCardRechargeDTO::Wrapper, dto),
        execEdit(dto)
    );

private:
private:
    ApplyOilCardRechargeJsonVO::Wrapper execApply(
        const ApplyOilCardRechargeDTO::Wrapper& dto);

    EditOilCardRechargeJsonVO::Wrapper execEdit(
        const EditOilCardRechargeDTO::Wrapper& dto);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_OIL_CARD_RECHARGE_CONTROLLER_H_