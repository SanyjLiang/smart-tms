#pragma once
#ifndef _APPLY_OIL_CARD_RECHARGE_VO_
#define _APPLY_OIL_CARD_RECHARGE_VO_

#include "../GlobalInclude.h"

/**
 * 申请油卡充值 JSON 响应包装
 */


#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 申请油卡充值视图对象
 */
class ApplyOilCardRechargeVO : public oatpp::DTO
{
    DTO_INIT(ApplyOilCardRechargeVO, DTO);

    // 充值申请ID
    API_DTO_FIELD_DEFAULT(Int64, rechargeApplyId,
        ZH_WORDS_GETTER("oilCardRecharge.field.rechargeApplyId"));

    // 充值申请单号
    API_DTO_FIELD_DEFAULT(String, rechargeApplyNo,
        ZH_WORDS_GETTER("oilCardRecharge.field.rechargeApplyNo"));

    // 车辆ID
    API_DTO_FIELD_DEFAULT(Int64, vehicleId,
        ZH_WORDS_GETTER("oilCardRecharge.field.vehicleId"));

    // 油卡ID
    API_DTO_FIELD_DEFAULT(Int64, oilCardId,
        ZH_WORDS_GETTER("oilCardRecharge.field.oilCardId"));

    // 申请金额
    API_DTO_FIELD_DEFAULT(Float64, amount,
        ZH_WORDS_GETTER("oilCardRecharge.field.amount"));

    // 凭证
    API_DTO_FIELD_DEFAULT(String, voucher,
        ZH_WORDS_GETTER("oilCardRecharge.field.voucher"));

    // 备注
    API_DTO_FIELD_DEFAULT(String, remark,
        ZH_WORDS_GETTER("oilCardRecharge.field.remark"));

    // 审核状态
    API_DTO_FIELD_DEFAULT(Int32, auditStatus,
        ZH_WORDS_GETTER("oilCardRecharge.field.auditStatus"));

    // 审核状态名称
    API_DTO_FIELD_DEFAULT(String, auditStatusName,
        ZH_WORDS_GETTER("oilCardRecharge.field.auditStatusName"));

    // 创建时间
    API_DTO_FIELD_DEFAULT(String, createTime,
        ZH_WORDS_GETTER("oilCardRecharge.field.createTime"));
};
class ApplyOilCardRechargeJsonVO
    : public JsonVO<ApplyOilCardRechargeVO::Wrapper>
{
    DTO_INIT(ApplyOilCardRechargeJsonVO,
        JsonVO<ApplyOilCardRechargeVO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)

#endif // !_APPLY_OIL_CARD_RECHARGE_VO_ARGE_JSON_VO_