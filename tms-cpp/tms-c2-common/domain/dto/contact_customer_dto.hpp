#pragma once
#include "stdafx.h"
#include <algorithm>
#include <cctype>
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Contact Customer Message DTO
 * The login user is identified by the token, only the message content is submitted.
 */
class ContactCustomerSubmitDTO : public oatpp::DTO {
    DTO_INIT(ContactCustomerSubmitDTO, DTO)
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = u8"\u7559\u8a00\u5185\u5bb9";
        info->required = true;
    }

public:
    std::string validate() const
    {
        const std::string contentText = content ? content.getValue("") : "";
        if (contentText.empty() || std::all_of(contentText.begin(), contentText.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "contact content is required";
        }
        if (contentText.size() > 500)
        {
            return "contact content exceeds 500 characters";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
