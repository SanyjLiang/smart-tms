#pragma once

#include <cstdint>
#include "domain/dto/data_selection/DriverNameDTO.h"
#include "domain/dto/data_selection/FleetNameDTO.h"
#include "domain/dto/data_selection/InTransitCostCategoryDTO.h"
#include "domain/dto/data_selection/ShipperNameDTO.h"
#include "domain/query/data_selection/DriverNameQuery.h"
#include "domain/query/data_selection/FleetNameQuery.h"
#include "domain/query/data_selection/InTransitCostCategoryQuery.h"
#include "domain/query/data_selection/ShipperNameQuery.h"

// Business logic for the public data selection APIs.
class DataSelectionService
{
public:
	// Query fleet names with condition and pagination for the given enterprise.
	FleetNamePageDTO::Wrapper listFleetNames(const FleetNameQuery::Wrapper& query, int64_t enterpriseId);
	ShipperPageVO::Wrapper listShipperNames(const ShipperNameQuery::Wrapper& query, int64_t enterpriseId);
	// Query driver names with condition and pagination for the given enterprise.
	DriverPageVO::Wrapper listDriverNames(const DriverNameQuery::Wrapper& query, int64_t enterpriseId);
	// Query the in-transit cost categories that match the condition.
	oatpp::List<CarCostCategoryDTO::Wrapper> listCarCostCategories(const InTransitCostCategoryQuery::Wrapper& query);
};
