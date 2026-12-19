#pragma once

#include "oatpp/core/Types.hpp"
#include "oatpp/core/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class OperatorLogAddDTO : public oatpp::DTO {
    DTO_INIT(OperatorLogAddDTO, DTO);

    DTO_FIELD(oatpp::Int64, operateUserId);
    DTO_FIELD(oatpp::String, operateUserName);
    DTO_FIELD(oatpp::Int64, enterpriseId);
    DTO_FIELD(oatpp::String, module);
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD(oatpp::String, url);
    DTO_FIELD(oatpp::String, method);
    DTO_FIELD(oatpp::Int32, successFlag);
    DTO_FIELD(oatpp::String, failReason);
};

#include OATPP_CODEGEN_END(DTO)