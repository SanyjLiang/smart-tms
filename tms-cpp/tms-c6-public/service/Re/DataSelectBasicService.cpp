/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/29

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
#include "DataSelectBasicService.h"
#include "dao/Re/DataSelectDAO.h"

VehicleNamePageDTO::Wrapper DataSelectBasicService::queryVehicleNames(const VehicleNameQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto page = VehicleNamePageDTO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;
	DataSelectDAO dao;
	const auto employeeId = std::stoll(payload.getId());
	auto total = dao.countVehicles(query, employeeId);
	page->total = static_cast<v_int64>(total);
	page->calcPages();
	for (auto& row : dao.selectVehicles(query, employeeId))
		page->addData(row);
	return page;
}

oatpp::List<EmployeeNameDTO::Wrapper> DataSelectBasicService::queryEmployeeNames(const EmployeeNameQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto rows = oatpp::List<EmployeeNameDTO::Wrapper>::createShared();
	DataSelectDAO dao;
	for (auto& row : dao.selectEmployees(query, std::stoll(payload.getId())))
		rows->push_back(row);
	return rows;
}
