#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FleetNameDTO : public oatpp::DTO
{
    DTO_INIT(FleetNameDTO, oatpp::DTO);

    DTO_FIELD(oatpp::UInt64, fleetId);
    DTO_FIELD_INFO(fleetId) {
        info->description = ZH_WORDS_GETTER("data_selection.field.fleet_id");
        info->required = true;
    }

    DTO_FIELD(oatpp::String, fleetName);
    DTO_FIELD_INFO(fleetName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.fleet_name");
        info->required = true;
    }

    DTO_FIELD(oatpp::String, captainName);
    DTO_FIELD_INFO(captainName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.captain_name");
    }
};

class FleetNamePageDTO : public PageDTO<FleetNameDTO::Wrapper>
{
    DTO_INIT(FleetNamePageDTO, PageDTO<FleetNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

