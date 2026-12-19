#pragma once
#ifndef _CARGOVO_H_
#define _CARGOVO_H_

#include "domain/vo/JsonVO.h"
#include "domain/dto/order/BusinessTypeOptionDTO.h"
#include "domain/dto/order/CabinetTypeOptionDTO.h"
#include "domain/dto/order/GoodsOptionDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 业务类型列表响应对象，data 为数组
class BusinessTypesJsonVO : public JsonVO<oatpp::List<BusinessTypeOptionDTO::Wrapper>>
{
    DTO_INIT(BusinessTypesJsonVO, JsonVO<oatpp::List<BusinessTypeOptionDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)

#include OATPP_CODEGEN_BEGIN(DTO)

// 柜型列表响应对象，data 为数组
class CabinetTypesJsonVO : public JsonVO<oatpp::List<CabinetTypeOptionDTO::Wrapper>>
{
    DTO_INIT(CabinetTypesJsonVO, JsonVO<oatpp::List<CabinetTypeOptionDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)

#include OATPP_CODEGEN_BEGIN(DTO)

// 货物分页响应对象，data 为分页对象
class GoodsPageJsonVO : public JsonVO<GoodsPageDTO::Wrapper>
{
    DTO_INIT(GoodsPageJsonVO, JsonVO<GoodsPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CARGOVO_H_