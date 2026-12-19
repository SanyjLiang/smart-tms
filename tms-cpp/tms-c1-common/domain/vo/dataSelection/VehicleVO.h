#pragma once
#ifndef _DATA_SELECTION_VEHICLE_VO_
#define _DATA_SELECTION_VEHICLE_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class VehicleVO : public oatpp::DTO
{
	DTO_INIT(VehicleVO, DTO);

	DTO_FIELD(Int64, vehicleId);
	DTO_FIELD_INFO(vehicleId)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.vehicleId");
	}

	DTO_FIELD(String, vehicleNumber);
	DTO_FIELD_INFO(vehicleNumber)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.vehicleNumber");
	}
};

class VehiclePageVO : public PageDTO<VehicleVO::Wrapper>
{
	DTO_INIT(VehiclePageVO, PageDTO<VehicleVO::Wrapper>);
};

class VehicleJsonVO : public JsonVO<VehiclePageVO::Wrapper>
{
	DTO_INIT(VehicleJsonVO, JsonVO<VehiclePageVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif
