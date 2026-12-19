#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class CommonResultVO : public oatpp::DTO {
    DTO_INIT(CommonResultVO, DTO)
        DTO_FIELD(oatpp::Int32, code);
    DTO_FIELD(oatpp::String, msg);

    CommonResultVO() {
        code = 0;
        msg = "success";
    }
};

#include OATPP_CODEGEN_END(DTO)
