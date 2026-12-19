#pragma once
#include "stdafx.h"
#include <algorithm>
#include <cctype>
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackQuery : public PageQuery {
    DTO_INIT(FeedbackQuery, PageQuery)
    DTO_FIELD(oatpp::String, searchWord);
    DTO_FIELD(oatpp::String, startDate);
    DTO_FIELD(oatpp::String, endDate);

public:
    std::string validate() const
    {
        if (!pageIndex || pageIndex.getValue(0) < 1)
        {
            return "pageIndex must be at least 1";
        }
        if (!pageSize || pageSize.getValue(0) < 1 || pageSize.getValue(0) > 100)
        {
            return "pageSize must be between 1 and 100";
        }
        if (searchWord && searchWord.getValue("").size() > 25)
        {
            return "searchWord exceeds 25 characters";
        }

        const auto isDate = [](const std::string& value) {
            if (value.size() != 10 || value[4] != '-' || value[7] != '-')
            {
                return false;
            }
            for (std::size_t i = 0; i < value.size(); ++i)
            {
                if (i == 4 || i == 7)
                {
                    continue;
                }
                if (std::isdigit(static_cast<unsigned char>(value[i])) == 0)
                {
                    return false;
                }
            }
            return true;
        };

        const std::string start = startDate ? startDate.getValue("") : "";
        const std::string end = endDate ? endDate.getValue("") : "";
        if (!start.empty() && !isDate(start))
        {
            return "startDate must use YYYY-MM-DD";
        }
        if (!end.empty() && !isDate(end))
        {
            return "endDate must use YYYY-MM-DD";
        }
        if (!start.empty() && !end.empty() && start > end)
        {
            return "startDate cannot be later than endDate";
        }
        return "";
    }
};

class FeedbackDetailQuery : public oatpp::DTO {
    DTO_INIT(FeedbackDetailQuery, DTO)
    DTO_FIELD(oatpp::Int64, feedbackId);
    DTO_FIELD_INFO(feedbackId) {
        info->description = u8"\u53cd\u9988ID";
        info->required = true;
    }

public:
    std::string validate() const
    {
        if (!feedbackId || feedbackId.getValue(0) <= 0)
        {
            return "feedbackId must be greater than 0";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
