#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class InTransitCostCategoryQuery : public oatpp::DTO
{
    DTO_INIT(InTransitCostCategoryQuery, oatpp::DTO);

    // Optional payment mode: 1 cash, 2 oil card, 3 ETC card. Absent means all modes.
    DTO_FIELD(oatpp::Int32, payMode);
    DTO_FIELD_INFO(payMode) {
        info->description = ZH_WORDS_GETTER("data_selection.field.pay_mode");
        info->required = false;
    }

    // Optional cost type: 10 cash, 20 oil, 30 ETC, 40 urea. Absent means all types.
    DTO_FIELD(oatpp::Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->description = ZH_WORDS_GETTER("data_selection.field.cost_type");
        info->required = false;
    }

    DTO_FIELD(oatpp::String, keywords);
    DTO_FIELD_INFO(keywords) {
        info->description = ZH_WORDS_GETTER("data_selection.field.keywords");
        info->required = false;
    }

public:
    // Register the endpoint query parameters in the order defined by the interface spec.
    static void addEndpointParams(oatpp::web::server::api::Endpoint::Info& info)
    {
        auto& payModeParam = info.queryParams.add<oatpp::Int32>("payMode");
        payModeParam.description = ZH_WORDS_GETTER("data_selection.field.pay_mode");
        payModeParam.required = false;

        auto& costTypeParam = info.queryParams.add<oatpp::Int32>("costType");
        costTypeParam.description = ZH_WORDS_GETTER("data_selection.field.cost_type");
        costTypeParam.required = false;

        auto& keywordsParam = info.queryParams.add<oatpp::String>("keywords");
        keywordsParam.description = ZH_WORDS_GETTER("data_selection.field.keywords");
        keywordsParam.required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)

