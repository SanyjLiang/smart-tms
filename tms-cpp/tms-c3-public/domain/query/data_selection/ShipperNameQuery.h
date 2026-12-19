#pragma once

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class ShipperNameQuery : public PageQuery
{
    DTO_INIT(ShipperNameQuery, PageQuery);

    DTO_FIELD(oatpp::String, consignor);
    DTO_FIELD_INFO(consignor) {
        info->description = ZH_WORDS_GETTER("data_selection.field.consignor");
        info->required = false;
    }

public:
    // Register the endpoint query parameters in the order defined by the interface spec.
    static void addEndpointParams(oatpp::web::server::api::Endpoint::Info& info)
    {
        auto& pageIndexParam = info.queryParams.add<oatpp::UInt64>("pageIndex");
        pageIndexParam.description = "curr page index";
        pageIndexParam.addExample("default", oatpp::UInt64(1));
        pageIndexParam.required = false;

        auto& pageSizeParam = info.queryParams.add<oatpp::UInt64>("pageSize");
        pageSizeParam.description = "curr page size";
        pageSizeParam.addExample("default", oatpp::UInt64(10));
        pageSizeParam.required = false;

        auto& consignorParam = info.queryParams.add<oatpp::String>("consignor");
        consignorParam.description = ZH_WORDS_GETTER("data_selection.field.consignor");
        consignorParam.required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)

