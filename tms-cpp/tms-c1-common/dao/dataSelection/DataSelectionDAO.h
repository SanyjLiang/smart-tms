#pragma once
#ifndef _DATA_SELECTION_DAO_
#define _DATA_SELECTION_DAO_

#include "BaseDAO.h"
#include "domain/do/dataSelection/DriverDO.h"
#include "domain/do/dataSelection/VehicleDO.h"
#include "domain/do/dataSelection/BracketDO.h"
#include "domain/query/dataSelection/DriverNameQuery.h"
#include "domain/query/dataSelection/VehicleNameQuery.h"
#include "domain/query/dataSelection/TrailerNameQuery.h"
#include <cstdint>
#include <list>
#include <sstream>
#include <string>

class DataSelectionDAO : public BaseDAO
{
private:
	void appendContainsCondition(
		std::ostringstream& sql,
		SqlParams& params,
		const std::string& value,
		const std::string& column);

	std::string buildDriverCondition(
		const DriverNameQuery::Wrapper& query,
		SqlParams& params);
	std::string buildVehicleCondition(
		const VehicleNameQuery::Wrapper& query,
		SqlParams& params);
	std::string buildTrailerCondition(
		const TrailerNameQuery::Wrapper& query,
		SqlParams& params);

public:
	uint64_t countDrivers(const DriverNameQuery::Wrapper& query);
	std::list<DriverDO> selectDriversWithPage(
		const DriverNameQuery::Wrapper& query);

	uint64_t countVehicles(const VehicleNameQuery::Wrapper& query);
	std::list<VehicleDO> selectVehiclesWithPage(
		const VehicleNameQuery::Wrapper& query);

	uint64_t countTrailers(const TrailerNameQuery::Wrapper& query);
	std::list<BracketDO> selectTrailersWithPage(
		const TrailerNameQuery::Wrapper& query);
};

#endif
