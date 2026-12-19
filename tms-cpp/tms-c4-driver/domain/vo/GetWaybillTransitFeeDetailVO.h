#pragma once
#ifndef _GET_WAYBILL_TRANSIT_FEE_DETAIL_VO_
#define _GET_WAYBILL_TRANSIT_FEE_DETAIL_VO_

#include "../GlobalInclude.h"

/**
 * 获取在途费用详情 JSON 响应包装
 */

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 在途费用明细项
 */
class WaybillTransitCostItemVO : public oatpp::DTO
{
    DTO_INIT(WaybillTransitCostItemVO, DTO);

    // 费用明细ID
    API_DTO_FIELD_DEFAULT(Int64, costId,
        ZH_WORDS_GETTER("waybillTransitFee.field.costId"));

    // 费用类型
    API_DTO_FIELD_DEFAULT(String, costType,
        ZH_WORDS_GETTER("waybillTransitFee.field.costType"));

    // 费用类型名称
    API_DTO_FIELD_DEFAULT(String, costTypeName,
        ZH_WORDS_GETTER("waybillTransitFee.field.costTypeName"));

    // 费用金额
    API_DTO_FIELD_DEFAULT(Float64, costAmount,
        ZH_WORDS_GETTER("waybillTransitFee.field.costAmount"));

    // 费用产生时间
    API_DTO_FIELD_DEFAULT(String, costTime,
        ZH_WORDS_GETTER("waybillTransitFee.field.costTime"));

    // 油卡ID
    API_DTO_FIELD_DEFAULT(Int64, oilCardId,
        ZH_WORDS_GETTER("waybillTransitFee.field.oilCardId"));

    // ETC卡ID
    API_DTO_FIELD_DEFAULT(Int64, etcId,
        ZH_WORDS_GETTER("waybillTransitFee.field.etcId"));
};

/**
 * 获取指定运单在途费用详情视图对象
 */
class GetWaybillTransitFeeDetailVO : public oatpp::DTO
{
    DTO_INIT(GetWaybillTransitFeeDetailVO, DTO);

    // 运单号
    API_DTO_FIELD_DEFAULT(String, waybillNo,
        ZH_WORDS_GETTER("waybillTransitFee.field.waybillNo"));

    // 总金额
    API_DTO_FIELD_DEFAULT(Float64, totalAmount,
        ZH_WORDS_GETTER("waybillTransitFee.field.totalAmount"));

    // 支出合计
    API_DTO_FIELD_DEFAULT(Float64, totalExpense,
        ZH_WORDS_GETTER("waybillTransitFee.field.totalExpense"));

    // 收入合计
    API_DTO_FIELD_DEFAULT(Float64, totalIncome,
        ZH_WORDS_GETTER("waybillTransitFee.field.totalIncome"));

    // 费用明细列表
    API_DTO_FIELD_DEFAULT(List<Object<WaybillTransitCostItemVO>>, list,
        ZH_WORDS_GETTER("waybillTransitFee.field.list"));
};


class GetWaybillTransitFeeDetailJsonVO
    : public JsonVO<GetWaybillTransitFeeDetailVO::Wrapper>
{
    DTO_INIT(GetWaybillTransitFeeDetailJsonVO,
        JsonVO<GetWaybillTransitFeeDetailVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_GET_WAYBILL_TRANSIT_FEE_DETAIL_VO_/ !_GET_WAYBILL_TRANSIT_FEE_DETAIL_JSON_VO_