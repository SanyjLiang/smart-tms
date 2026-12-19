#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class AgreementVO : public oatpp::DTO {
    DTO_INIT(AgreementVO, DTO)
    DTO_FIELD(oatpp::String, type);
    DTO_FIELD_INFO(type) {
        info->description = u8"\u534f\u8bae\u7c7b\u578b";
    }
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = u8"\u534f\u8bae\u5185\u5bb9";
    }
};

#include OATPP_CODEGEN_END(DTO)
