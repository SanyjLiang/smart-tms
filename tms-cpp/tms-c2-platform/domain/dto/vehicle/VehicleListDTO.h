#pragma once

#ifndef _VEHICLE_LIST_DTO_
#define _VEHICLE_LIST_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class VehicleListDTO : public oatpp::DTO
{
	DTO_INIT(VehicleListDTO , DTO);

	API_DTO_FIELD_DEFAULT(String , vehicleId , ZH_WORDS_GETTER("vehicle.query-all.field.vehicleId"));
	API_DTO_FIELD_DEFAULT(String , vehicleNumber , ZH_WORDS_GETTER("vehicle.query-all.field.vehicleNumber"));
	API_DTO_FIELD_DEFAULT(String , vehicleType , ZH_WORDS_GETTER("vehicle.query-all.field.vehicleType"));
	API_DTO_FIELD_DEFAULT(Int32 , businessMode , ZH_WORDS_GETTER("vehicle.query-all.field.businessMode"));
	API_DTO_FIELD_DEFAULT(Int32 , ownerType , ZH_WORDS_GETTER("vehicle.query-all.field.ownerType"));
	API_DTO_FIELD_DEFAULT(Int32 , auditStatus , ZH_WORDS_GETTER("vehicle.query-all.field.auditStatus"));
	API_DTO_FIELD_DEFAULT(Boolean , disabledFlag , ZH_WORDS_GETTER("vehicle.query-all.field.disabledFlag"));
	API_DTO_FIELD_DEFAULT(String , bracketNo , ZH_WORDS_GETTER("vehicle.query-all.field.bracketNo"));
	API_DTO_FIELD_DEFAULT(String , driverNames , ZH_WORDS_GETTER("vehicle.query-all.field.driverNames"));
};

class VehiclePageDTO : public PageDTO<VehicleListDTO::Wrapper>
{
	DTO_INIT(VehiclePageDTO , PageDTO<VehicleListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_VEHICLE_LIST_DTO_
