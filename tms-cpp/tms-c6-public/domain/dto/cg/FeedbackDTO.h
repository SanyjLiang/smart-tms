#pragma once

#ifndef TMS_C6_FEEDBACK_DTO_H
#define TMS_C6_FEEDBACK_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackSubmitDTO : public oatpp::DTO
{
    DTO_INIT(FeedbackSubmitDTO, DTO);

    API_DTO_FIELD(String, content, ZH_WORDS_GETTER("feedback.field.content"), true, "");
    API_DTO_FIELD(oatpp::List<String>, imageUrlList, ZH_WORDS_GETTER("feedback.field.image-url-list"), false, {});

    // Returns an error message when the payload is invalid, otherwise nullptr.
    oatpp::String validate() const
    {
        if (!content || content->empty())
            return "feedback content is required";
        if (content->size() > 140)
            return "feedback content exceeds 140 characters";
        if (imageUrlList && imageUrlList->size() > 6)
            return "feedback image count exceeds 6";

        size_t totalSize = 2;
        if (imageUrlList)
        {
            for (const auto& url : *imageUrlList)
            {
                if (!url || url->empty())
                    return "feedback image url cannot be empty";
                totalSize += url->size() + 4;
            }
        }
        if (totalSize > 500)
            return "feedback images exceed storage limit";
        return nullptr;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif
