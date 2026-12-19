#pragma once

#include "domain/query/hermir/NameSelectionQuery.h"
#include "domain/vo/hermir/NameSelectionVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class NameSelectionController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(NameSelectionController);

public:
	ENDPOINT_INFO(getDriverNames) {
		using namespace oatpp;
		API_DEF_ADD_AUTH();
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("data-selection.driver.summary"));
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("data-selection.tag"));
		info->description = ZH_WORDS_GETTER("data-selection.description");
		API_DEF_QUERY_PARAM_BUILD(DriverNameQuery);
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
		info->addResponse<DriverNamePageJsonVO::Wrapper>(Status::CODE_200, "application/json")
			.addExample("sample", createDriverExample());
	}
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/data-selection/query-driver", getDriverNames,
		QUERIES(QueryParams, queryParams), execGetDriverNames(queryParams));

	ENDPOINT_INFO(getFleetNames) {
		using namespace oatpp;
		API_DEF_ADD_AUTH();
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("data-selection.fleet.summary"));
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("data-selection.tag"));
		info->description = ZH_WORDS_GETTER("data-selection.fleet.description");
		API_DEF_QUERY_PARAM_BUILD(FleetNameQuery);
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
		info->addResponse<FleetNamePageJsonVO::Wrapper>(Status::CODE_200, "application/json")
			.addExample("sample", createFleetExample());
	}
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/data-selection/query-fleet", getFleetNames,
		QUERIES(QueryParams, queryParams), execGetFleetNames(queryParams));

private:
	DriverNamePageJsonVO::Wrapper execGetDriverNames(const QueryParams& queryParams);
	FleetNamePageJsonVO::Wrapper execGetFleetNames(const QueryParams& queryParams);
	static DriverNamePageJsonVO::Wrapper createDriverExample();
	static FleetNamePageJsonVO::Wrapper createFleetExample();
};

#include OATPP_CODEGEN_END(ApiController)
