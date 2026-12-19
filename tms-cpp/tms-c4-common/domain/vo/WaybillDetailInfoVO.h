#pragma once
#ifndef _WAYBILL_DETAIL_INFO_VO_H_
#define _WAYBILL_DETAIL_INFO_VO_H_

#include "domain/GlobalInclude.h"
#include "domain/dto/WaybillSummaryDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 运单详情响应包装
class WaybillDetailInfoJsonVO
    : public JsonVO<WaybillSummaryDTO::Wrapper>
{
    DTO_INIT(
        WaybillDetailInfoJsonVO,
        JsonVO<WaybillSummaryDTO::Wrapper>
    );
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_DETAIL_INFO_VO_H_
