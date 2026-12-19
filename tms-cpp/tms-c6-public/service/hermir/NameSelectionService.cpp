/*
 Copyright Zero One Star. All rights reserved.

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "NameSelectionService.h"
#include "dao/hermir/NameSelectionDAO.h"
#include "dao/hermir/ReadQuery.h"

DriverNamePageDTO::Wrapper NameSelectionService::listDrivers(const DriverNameQuery::Wrapper& query)
{
	if (!query || !query->isValid()) throw std::invalid_argument("Invalid driver query");
	hermir::requireDatabase();
	NameSelectionDAO dao;
	auto page = DriverNamePageDTO::createShared();
	page->initAll(query->pageIndex, query->pageSize, v_int64(0), v_int64(0),
		oatpp::List<DriverNameDTO::Wrapper>::createShared());
	page->total = static_cast<v_int64>(dao.countDrivers(query));
	page->calcPages();
	if ((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10) >=
		static_cast<std::uint64_t>(page->total.getValue(0))) return page;
	for (const auto& data : dao.selectDrivers(query))
	{
		auto dto = DriverNameDTO::createShared();
		dto->driverId = data->getDriverId();
		dto->driverName = data->getDriverName();
		page->addData(dto);
	}
	return page;
}

FleetNamePageDTO::Wrapper NameSelectionService::listFleets(const FleetNameQuery::Wrapper& query)
{
	if (!query || !query->isValid()) throw std::invalid_argument("Invalid fleet query");
	hermir::requireDatabase();
	NameSelectionDAO dao;
	auto page = FleetNamePageDTO::createShared();
	page->initAll(query->pageIndex, query->pageSize, v_int64(0), v_int64(0),
		oatpp::List<FleetNameDTO::Wrapper>::createShared());
	page->total = static_cast<v_int64>(dao.countFleets(query));
	page->calcPages();
	if ((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10) >=
		static_cast<std::uint64_t>(page->total.getValue(0))) return page;
	for (const auto& data : dao.selectFleets(query))
	{
		auto dto = FleetNameDTO::createShared();
		dto->fleetId = data->getFleetId();
		dto->fleetName = data->getFleetName();
		page->addData(dto);
	}
	return page;
}
