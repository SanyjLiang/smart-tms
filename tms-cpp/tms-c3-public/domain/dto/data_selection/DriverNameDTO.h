#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverVO : public oatpp::DTO
{
    DTO_INIT(DriverVO, oatpp::DTO);

    DTO_FIELD(oatpp::UInt64, driverId);
    DTO_FIELD_INFO(driverId) {
        info->description = ZH_WORDS_GETTER("data_selection.field.driver_id");
        info->required = true;
    }

    DTO_FIELD(oatpp::String, driverName);
    DTO_FIELD_INFO(driverName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.driver_name");
        info->required = true;
    }

    DTO_FIELD(oatpp::String, telephone);
    DTO_FIELD_INFO(telephone) {
        info->description = "";
        info->required = true;
    }
};

class DriverPageVO : public PageDTO<DriverVO::Wrapper>
{
    DTO_INIT(DriverPageVO, PageDTO<DriverVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

