#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class AgreementQuery : public oatpp::DTO {
    DTO_INIT(AgreementQuery, DTO)
    DTO_FIELD(oatpp::String, type);

public:
    std::string validate() const
    {
        if (!type)
        {
            return "agreement type is required";
        }
        const std::string value = type.getValue("");
        if (value != "user_agreement" && value != "privacy_agreement")
        {
            return "unsupported agreement type";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
