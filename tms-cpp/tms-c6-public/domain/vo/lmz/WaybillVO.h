#pragma once
#ifndef _LMZ_WAYBILL_VO_WAYBILL_VO_
#define _LMZ_WAYBILL_VO_WAYBILL_VO_
#include "../../GlobalInclude.h"
#include "../../dto/lmz/WaybillDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class GetLoadingUnloadingListVO : public JsonVO<oatpp::List<GetLoadingUnloadingListDTO::Wrapper>>
{
	DTO_INIT(GetLoadingUnloadingListVO, JsonVO<oatpp::List<GetLoadingUnloadingListDTO::Wrapper>>);
};

class GetWaybillDetailVO : public JsonVO<GetWaybillDetailDTO::Wrapper>
{
	DTO_INIT(GetWaybillDetailVO, JsonVO<GetWaybillDetailDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
#endif // !_LMZ_WAYBILL_VO_WAYBILL_VO_
