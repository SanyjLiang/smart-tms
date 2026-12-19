#pragma once

#include "domain/GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNameDTO : public oatpp::DTO
{
	DTO_INIT(DriverNameDTO, DTO);

	DTO_FIELD(Int64, driverId, "driver_id") = 2001;
	DTO_FIELD_INFO(driverId) { info->description = ZH_WORDS_GETTER("data-selection.field.driverId"); }
	DTO_FIELD(String, driverName, "driver_name") = ZH_WORDS_GETTER("name-selection.driver.sample");
	DTO_FIELD_INFO(driverName) { info->description = ZH_WORDS_GETTER("data-selection.field.driverName"); }
};

class FleetNameDTO : public oatpp::DTO
{
	DTO_INIT(FleetNameDTO, DTO);

	DTO_FIELD(Int64, fleetId, "fleet_id") = 3001;
	DTO_FIELD_INFO(fleetId) { info->description = ZH_WORDS_GETTER("data-selection.field.fleetId"); }
	DTO_FIELD(String, fleetName, "fleet_name") = ZH_WORDS_GETTER("name-selection.fleet.sample");
	DTO_FIELD_INFO(fleetName) { info->description = ZH_WORDS_GETTER("data-selection.field.fleetName"); }
};

class DriverNamePageDTO : public PageDTO<DriverNameDTO::Wrapper>
{
	DTO_INIT(DriverNamePageDTO, PageDTO<DriverNameDTO::Wrapper>);
};

class FleetNamePageDTO : public PageDTO<FleetNameDTO::Wrapper>
{
	DTO_INIT(FleetNamePageDTO, PageDTO<FleetNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
