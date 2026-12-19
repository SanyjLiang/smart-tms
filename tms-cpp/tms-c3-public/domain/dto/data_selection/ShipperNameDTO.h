#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class ShipperVO : public oatpp::DTO
{
    DTO_INIT(ShipperVO, oatpp::DTO);

    DTO_FIELD(oatpp::UInt64, shipperId);
    DTO_FIELD_INFO(shipperId) {
        info->description = ZH_WORDS_GETTER("data_selection.field.shipper_id");
        info->required = true;
    }

    DTO_FIELD(oatpp::String, consignor);
    DTO_FIELD_INFO(consignor) {
        info->description = ZH_WORDS_GETTER("data_selection.field.consignor");
        info->required = true;
    }
};

class ShipperPageVO : public PageDTO<ShipperVO::Wrapper>
{
    DTO_INIT(ShipperPageVO, PageDTO<ShipperVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

