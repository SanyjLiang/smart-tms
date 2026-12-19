#pragma once

#ifndef TMS_C6_CUSTOMER_SERVICE_DTO_H
#define TMS_C6_CUSTOMER_SERVICE_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class ContactCustomerSubmitDTO : public oatpp::DTO
{
    DTO_INIT(ContactCustomerSubmitDTO, DTO);

    API_DTO_FIELD(String, content, ZH_WORDS_GETTER("customer-service.field.content"), true, "");

    // Returns an error message when the payload is invalid, otherwise nullptr.
    oatpp::String validate() const
    {
        if (!content || content->empty() || content->find_first_not_of(" \t\r\n") == std::string::npos)
            return "contact content is required";
        if (content->size() > 500)
            return "contact content exceeds 500 characters";
        return nullptr;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif
