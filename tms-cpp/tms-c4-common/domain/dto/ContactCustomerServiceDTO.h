#pragma once
#ifndef _CONTACT_CUSTOMER_SERVICE_DTO_H_
#define _CONTACT_CUSTOMER_SERVICE_DTO_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class QuickQuestionDTO : public oatpp::DTO
{
    DTO_INIT(QuickQuestionDTO, DTO);

    API_DTO_FIELD_REQUIRE(
        String,
        question,
        ZH_WORDS_GETTER("my.customer_service.question"),
        true
    );

    API_DTO_FIELD_REQUIRE(
        String,
        answer,
        ZH_WORDS_GETTER("my.customer_service.answer"),
        true
    );

    API_DTO_FIELD_DEFAULT(
        List<String>,
        keywords,
        ZH_WORDS_GETTER("my.customer_service.keywords")
    );
public:
    std::string validate()
    {
        if (!question || question->empty())
        {
            return "question invalidate.";
        }

        if (!answer || answer->empty())
        {
            return "answer invalidate.";
        }

        return "";
    }
};

class ContactCustomerServiceDTO : public oatpp::DTO
{
    DTO_INIT(ContactCustomerServiceDTO, DTO);

    API_DTO_FIELD_REQUIRE(
        String,
        name,
        ZH_WORDS_GETTER("my.customer_service.name"),
        true
    );

    API_DTO_FIELD_REQUIRE(
        String,
        phone,
        ZH_WORDS_GETTER("my.customer_service.phone"),
        true
    );

    API_DTO_FIELD_REQUIRE(
        String,
        workingHours,
        ZH_WORDS_GETTER("my.customer_service.working_hours"),
        true
    );

    API_DTO_FIELD_REQUIRE(
        String,
        welcomeText,
        ZH_WORDS_GETTER("my.customer_service.welcome_text"),
        true
    );

    API_DTO_FIELD_REQUIRE(
        List<QuickQuestionDTO::Wrapper>,
        quickQuestions,
        ZH_WORDS_GETTER("my.customer_service.quick_questions"),
        true
    );
public:
    std::string validate()
    {
        if (!name || name->empty())
        {
            return "name invalidate.";
        }

        if (!phone || phone->empty())
        {
            return "phone invalidate.";
        }

        if (!workingHours || workingHours->empty())
        {
            return "workingHours invalidate.";
        }

        if (!welcomeText || welcomeText->empty())
        {
            return "welcomeText invalidate.";
        }

        if (!quickQuestions || quickQuestions->size() != 4)
        {
            return "quickQuestions must contain exactly 4 items.";
        }

        for (auto item : *quickQuestions)
        {
            if (!item)
            {
                return "quickQuestion invalidate.";
            }

            std::string error = item->validate();
            if (!error.empty())
            {
                return error;
            }
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CONTACT_CUSTOMER_SERVICE_DTO_H_
