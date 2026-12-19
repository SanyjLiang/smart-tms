#pragma once
#ifndef _DATA_SELECTION_SERVICE_
#define _DATA_SELECTION_SERVICE_

#include "domain/query/dataSelection/DriverNameQuery.h"
#include "domain/query/dataSelection/VehicleNameQuery.h"
#include "domain/query/dataSelection/TrailerNameQuery.h"
#include "domain/vo/dataSelection/DriverVO.h"
#include "domain/vo/dataSelection/VehicleVO.h"
#include "domain/vo/dataSelection/TrailerNameVO.h"

class DataSelectionService
{
public:
	DriverPageVO::Wrapper queryDriverPage(
		const DriverNameQuery::Wrapper& query);

	VehiclePageVO::Wrapper queryVehiclePage(
		const VehicleNameQuery::Wrapper& query);

	TrailerNamePageDTO::Wrapper queryTrailerNames(
		const TrailerNameQuery::Wrapper& query);
};

#endif
