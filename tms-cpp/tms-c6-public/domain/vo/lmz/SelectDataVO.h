#pragma once
#ifndef _LMZ_DATA_SELECT_VO_DATA_SELECT_VO_
#define _LMZ_DATA_SELECT_VO_DATA_SELECT_VO_
#include "../../GlobalInclude.h"
#include "../../dto/lmz/SelectDataDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class GetShipperNamePageJsonVO : public JsonVO<GetShipperNamePageDTO::Wrapper>
{
	DTO_INIT(GetShipperNamePageJsonVO, JsonVO<GetShipperNamePageDTO::Wrapper>);
};


#include OATPP_CODEGEN_END(DTO)
#endif // !_LMZ_DATA_SELECT_VO_DATA_SELECT_VO_