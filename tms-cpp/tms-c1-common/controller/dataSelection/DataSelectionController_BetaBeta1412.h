#pragma once
#ifndef _DATA_SELECTION_CONTROLLER_BETABETA1412_
#define _DATA_SELECTION_CONTROLLER_BETABETA1412_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/dataSelection/DriverNameQuery.h"
#include "domain/query/dataSelection/VehicleNameQuery.h"
#include "domain/query/dataSelection/TrailerNameQuery.h"
#include "domain/vo/dataSelection/DriverVO.h"
#include "domain/vo/dataSelection/VehicleVO.h"
#include "domain/vo/dataSelection/TrailerNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("dataSelection.tags.t1")

class DataSelectionController_BetaBeta1412
	: public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DataSelectionController_BetaBeta1412);

public:
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("dataSelection.driver-name-list.summary"),
		queryDriverPage,
		DriverNameQuery,
		DriverJsonVO::Wrapper,
		API_TAG
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/data-selection/query-driver",
		queryDriverPage,
		DriverNameQuery,
		execQueryDriverPage(query)
	);

	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("dataSelection.vehicle-name-list.summary"),
		queryVehiclePage,
		VehicleNameQuery,
		VehicleJsonVO::Wrapper,
		API_TAG
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/data-selection/query-vehicle",
		queryVehiclePage,
		VehicleNameQuery,
		execQueryVehiclePage(query)
	);

	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("dataSelection.trailer-name-list.summary"),
		queryTrailerNames,
		TrailerNameQuery,
		TrailerNamePageJsonVO::Wrapper,
		API_TAG
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/data-selection/query-trailer",
		queryTrailerNames,
		TrailerNameQuery,
		execQueryTrailerNames(query)
	);

private:
	DriverJsonVO::Wrapper execQueryDriverPage(
		const DriverNameQuery::Wrapper& query);

	VehicleJsonVO::Wrapper execQueryVehiclePage(
		const VehicleNameQuery::Wrapper& query);

	TrailerNamePageJsonVO::Wrapper execQueryTrailerNames(
		const TrailerNameQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif
