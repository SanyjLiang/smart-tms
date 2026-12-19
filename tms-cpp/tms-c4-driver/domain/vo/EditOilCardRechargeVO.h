#pragma once
#ifndef _EDIT_OIL_CARD_RECHARGE_VO_
#define _EDIT_OIL_CARD_RECHARGE_VO_

#include "../GlobalInclude.h"
#include "ApplyOilCardRechargeVO.h"

/**
 * 编辑油卡充值 JSON 响应包装
 */


#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 编辑油卡充值视图对象
 */
class EditOilCardRechargeVO : public ApplyOilCardRechargeVO
{
    DTO_INIT(EditOilCardRechargeVO, ApplyOilCardRechargeVO);
};
class EditOilCardRechargeJsonVO
    : public JsonVO<EditOilCardRechargeVO::Wrapper>
{
    DTO_INIT(EditOilCardRechargeJsonVO,
        JsonVO<EditOilCardRechargeVO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)

#endif // !_EDIT_OIL_CARD_RECHARGE_VO__EDIT_OIL_CARD_RECHARGE_JSON_VO_