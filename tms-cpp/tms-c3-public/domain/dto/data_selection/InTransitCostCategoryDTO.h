#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostCategoryDTO : public oatpp::DTO
{
    DTO_INIT(CarCostCategoryDTO, oatpp::DTO);

    DTO_FIELD(oatpp::UInt64, categoryId);
    DTO_FIELD_INFO(categoryId) {
        info->description = ZH_WORDS_GETTER("data_selection.field.category_id");
    }

    DTO_FIELD(oatpp::Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->description = ZH_WORDS_GETTER("data_selection.field.cost_type");
    }

    DTO_FIELD(oatpp::String, categoryName);
    DTO_FIELD_INFO(categoryName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.category_name");
    }

    DTO_FIELD(oatpp::Int32, payMode);
    DTO_FIELD_INFO(payMode) {
        info->description = ZH_WORDS_GETTER("data_selection.field.pay_mode");
    }

    DTO_FIELD(oatpp::Int32, sort);
    DTO_FIELD_INFO(sort) {
        info->description = ZH_WORDS_GETTER("data_selection.field.sort");
    }

public:
    CarCostCategoryDTO()
    {
        categoryId = 1;
        costType = 10;
        categoryName = "Cash cost";
        payMode = 1;
        sort = 10;
    }
};

#include OATPP_CODEGEN_END(DTO)

