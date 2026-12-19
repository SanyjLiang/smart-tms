#pragma once
#ifndef _VEHICLE_NAME_QUERY_
#define _VEHICLE_NAME_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class VehicleNameQuery : public PageQuery
{
	DTO_INIT(VehicleNameQuery, PageQuery);

	DTO_FIELD(String, vehicleNumber) = "";
	DTO_FIELD_INFO(vehicleNumber)
	{
		info->description =
			ZH_WORDS_GETTER("dataSelection.field.vehicleNumber");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif
