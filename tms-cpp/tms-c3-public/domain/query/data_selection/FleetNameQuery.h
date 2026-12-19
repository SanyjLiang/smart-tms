#pragma once

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FleetNameQuery : public PageQuery
{
    DTO_INIT(FleetNameQuery, PageQuery);

    DTO_FIELD(oatpp::String, fleetName);
    DTO_FIELD_INFO(fleetName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.fleet_name_filter");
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

        auto& fleetNameParam = info.queryParams.add<oatpp::String>("fleetName");
        fleetNameParam.description = ZH_WORDS_GETTER("data_selection.field.fleet_name_filter");
        fleetNameParam.addExample("default", oatpp::String(""));
        fleetNameParam.required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)

