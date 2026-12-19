#pragma once
#include "stdafx.h"
#include <algorithm>
#include <cctype>
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Feedback Submit DTO
 */
class FeedbackSubmitDTO : public oatpp::DTO {
    DTO_INIT(FeedbackSubmitDTO, DTO)
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = u8"\u53cd\u9988\u5185\u5bb9";
        info->required = true;
    }
    DTO_FIELD(oatpp::List<oatpp::String>, imageUrlList);
    DTO_FIELD_INFO(imageUrlList) {
        info->description = u8"\u53cd\u9988\u56fe\u7247\u5217\u8868";
    }

public:
    std::string validate() const
    {
        const std::string text = content ? content.getValue("") : "";
        if (text.empty() || std::all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "feedback content is required";
        }
        if (text.size() > 140)
        {
            return "feedback content exceeds 140 characters";
        }
        if (!imageUrlList)
        {
            return "";
        }
        if (imageUrlList->size() > 6)
        {
            return "feedback image count exceeds 6";
        }
        std::size_t serializedLength = 2;
        for (const auto& item : *imageUrlList)
        {
            const std::string url = item ? item.getValue("") : "";
            if (url.empty())
            {
                return "feedback image url cannot be empty";
            }
            serializedLength += url.size() + 4;
        }
        if (serializedLength > 500)
        {
            return "feedback images exceed storage limit";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

