#pragma once

#include "domain/dto/hermir/WaybillVoucherDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillVoucherJsonVO : public JsonVO<WaybillVoucherDTO::Wrapper>
{
	DTO_INIT(WaybillVoucherJsonVO, JsonVO<WaybillVoucherDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
