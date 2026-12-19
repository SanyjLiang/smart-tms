#pragma once

#ifndef _VEHICLE_VO_
#define _VEHICLE_VO_

#include "../../GlobalInclude.h"
#include "../../dto/vehicle/VehicleListDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class VehiclePageJsonVO : public JsonVO<VehiclePageDTO::Wrapper>
{
	DTO_INIT(VehiclePageJsonVO , JsonVO<VehiclePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_VEHICLE_VO_
