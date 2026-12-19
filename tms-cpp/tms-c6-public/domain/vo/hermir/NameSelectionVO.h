#pragma once

#include "domain/dto/hermir/NameSelectionDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNamePageJsonVO : public JsonVO<DriverNamePageDTO::Wrapper>
{
	DTO_INIT(DriverNamePageJsonVO, JsonVO<DriverNamePageDTO::Wrapper>);
};

class FleetNamePageJsonVO : public JsonVO<FleetNamePageDTO::Wrapper>
{
	DTO_INIT(FleetNamePageJsonVO, JsonVO<FleetNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
