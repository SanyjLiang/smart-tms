/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/24 15:40:00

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
#include "DriverBankService.h"
#include "dao/driverbank/DriverBankDAO.h"
#include <stdexcept>

DriverBankNameVOListVO::Wrapper DriverBankService::queryNameList(const DriverBankQuery::Wrapper& query, int64_t enterpriseId)
{
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}
	if (!query)
	{
		throw std::invalid_argument("query parameters are required");
	}
	const uint64_t driverId = query->driverId.getValue(0);
	if (driverId == 0)
	{
		throw std::invalid_argument("driverId is required");
	}
	DriverBankDAO dao;
	const std::list<PtrDriverBankDO> bankCards = dao.selectNameList(driverId, enterpriseId);
	// Convert the DO list into the response VO list
	auto vo = DriverBankNameVOListVO::createShared();
	for (const auto& bankCard : bankCards)
	{
		auto item = DriverBankNameVO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(item, bankCard, bankId, BankId, bankName, BankName);
		vo->data->push_back(item);
	}
	return vo;
}
