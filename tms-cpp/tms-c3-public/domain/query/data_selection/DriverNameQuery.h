#pragma once

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNameQuery : public PageQuery
{
    DTO_INIT(DriverNameQuery, PageQuery);

    DTO_FIELD(oatpp::String, telephone);
    DTO_FIELD_INFO(telephone) {
        info->description = "";
        info->required = false;
    }

    DTO_FIELD(oatpp::String, driverName);
    DTO_FIELD_INFO(driverName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.driver_name");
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

        auto& telephoneParam = info.queryParams.add<oatpp::String>("telephone");
        telephoneParam.description = "";
        telephoneParam.required = false;

        auto& driverNameParam = info.queryParams.add<oatpp::String>("driverName");
        driverNameParam.description = ZH_WORDS_GETTER("data_selection.field.driver_name");
        driverNameParam.required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)

