/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#include "WaybillCostService.h"

#include "SimpleDateTimeFormat.h"
#include "dao/waybill/WaybillCostDAO.h"

#include <cmath>
#include <list>
#include <stdexcept>
#include <string>

namespace
{
	// Sum of the amounts of the cost rows
	template<class Row>
	double sumAmount(const std::list<std::shared_ptr<Row>>& rows,
		double (Row::* getAmount)() const)
	{
		double total = 0.0;
		for (const auto& row : rows)
		{
			total += ((*row).*getAmount)();
		}
		return total;
	}

	// Round to two decimals so the summary keeps the money scale
	double roundMoney(double value)
	{
		return std::round(value * 100.0) / 100.0;
	}

	// The expense amount of one cost item must be a non negative number
	void validateAmount(double amount, const char* fieldName)
	{
		if (amount < 0.0)
		{
			throw std::invalid_argument(std::string(fieldName) + " must not be negative");
		}
	}
}

WaybillCostSummaryDTO::Wrapper WaybillCostService::queryCost(
	uint64_t waybillId, int64_t enterpriseId)
{
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}

	if (waybillId == 0)
	{
		throw std::invalid_argument("waybillId is required and must be a positive integer");
	}

	const uint64_t id = waybillId;

	WaybillCostDAO dao;
	if (!dao.existsWaybill(id, enterpriseId))
	{
		throw std::invalid_argument("waybill not found");
	}

	const std::list<PtrWaybillCostDO> costs = dao.selectCosts(id);
	const std::list<PtrWaybillReceiveCostDO> receiveCosts = dao.selectReceiveCosts(id);

	auto data = WaybillCostSummaryDTO::createShared();
	data->waybillId = static_cast<v_uint64>(id);
	data->costList = oatpp::List<WaybillCostDTO::Wrapper>::createShared();
	data->receiveCostList = oatpp::List<WaybillReceiveCostDTO::Wrapper>::createShared();

	for (const auto& row : costs)
	{
		auto item = WaybillCostDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(item, row,
			waybillCostId, WaybillCostId, waybillId, WaybillId, costItemId, CostItemId,
			costItemType, CostItemType, costItemCategory, CostItemCategory,
			costItemName, CostItemName, costAmount, CostAmount,
			paidCostAmount, PaidCostAmount, remark, Remark,
			createTime, CreateTime, updateTime, UpdateTime);
		data->costList->push_back(item);
	}

	for (const auto& row : receiveCosts)
	{
		auto item = WaybillReceiveCostDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(item, row,
			waybillReceiveCostId, WaybillReceiveCostId, waybillId, WaybillId,
			costItemId, CostItemId, costItemType, CostItemType,
			costItemCategory, CostItemCategory, costItemName, CostItemName,
			costAmount, CostAmount, remark, Remark,
			createTime, CreateTime, updateTime, UpdateTime);
		data->receiveCostList->push_back(item);
	}

	const double payableAmount = roundMoney(sumAmount<WaybillCostDO>(costs, &WaybillCostDO::getCostAmount));
	const double paidAmount = roundMoney(sumAmount<WaybillCostDO>(costs, &WaybillCostDO::getPaidCostAmount));
	const double receiveAmount =
		roundMoney(sumAmount<WaybillReceiveCostDO>(receiveCosts, &WaybillReceiveCostDO::getCostAmount));

	data->payableAmount = payableAmount;
	data->paidAmount = paidAmount;
	data->receiveAmount = receiveAmount;
	data->profitAmount = roundMoney(receiveAmount - payableAmount);
	return data;
}

WaybillCostResultDTO::Wrapper WaybillCostService::modifyCosts(
	const WaybillCostUpdateDTO::Wrapper& dto, int64_t enterpriseId)
{
	if (!dto)
	{
		throw std::invalid_argument("request body is required");
	}
	if (!dto->waybillId || dto->waybillId.getValue(0) == 0)
	{
		throw std::invalid_argument("waybillId is required and must be a positive integer");
	}
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}

	const bool hasCosts = dto->costItemList && !dto->costItemList->empty();
	const bool hasReceiveCosts = dto->receiveCostItemList && !dto->receiveCostItemList->empty();
	if (!hasCosts && !hasReceiveCosts)
	{
		throw std::invalid_argument("costItemList and receiveCostItemList are both empty");
	}

	const uint64_t id = dto->waybillId.getValue(0);

	WaybillCostDAO dao;
	if (!dao.existsWaybill(id, enterpriseId))
	{
		throw std::invalid_argument("waybill not found");
	}

	const std::string now = SimpleDateTimeFormat::format();

	// All the updates and the summary refresh belong to one transaction
	auto session = dao.getSqlSession();
	session->beginTransaction();
	try
	{
		if (hasCosts)
		{
			for (const auto& item : *dto->costItemList)
			{
				if (!item || !item->waybillCostId || item->waybillCostId.getValue(0) == 0)
				{
					throw std::invalid_argument("waybillCostId is required");
				}
				const double amount = item->costAmount.getValue(0);
				validateAmount(amount, "costAmount");

				const uint64_t costId = item->waybillCostId.getValue(0);
				const int affected = dao.updateCostItem(id,
					costId, amount,
					item->remark.getValue(""), now);
				if (affected == 0)
				{
					throw std::invalid_argument("payable cost item not found in this waybill");
				}
			}
		}

		if (hasReceiveCosts)
		{
			for (const auto& item : *dto->receiveCostItemList)
			{
				if (!item || !item->waybillReceiveCostId ||
					item->waybillReceiveCostId.getValue(0) == 0)
				{
					throw std::invalid_argument("waybillReceiveCostId is required");
				}
				const double amount = item->costAmount.getValue(0);
				validateAmount(amount, "costAmount");

				const uint64_t receiveCostId = item->waybillReceiveCostId.getValue(0);
				const int affected = dao.updateReceiveCostItem(id,
					receiveCostId, amount,
					item->remark.getValue(""), now);
				if (affected == 0)
				{
					throw std::invalid_argument("receivable cost item not found in this waybill");
				}
			}
		}

		// Refresh the amount summary of the waybill from the stored items
		const std::list<PtrWaybillCostDO> costs = dao.selectCosts(id);
		const std::list<PtrWaybillReceiveCostDO> receiveCosts = dao.selectReceiveCosts(id);
		const double payableAmount =
			roundMoney(sumAmount<WaybillCostDO>(costs, &WaybillCostDO::getCostAmount));
		const double receiveAmount =
			roundMoney(sumAmount<WaybillReceiveCostDO>(receiveCosts, &WaybillReceiveCostDO::getCostAmount));
		const double profitAmount = roundMoney(receiveAmount - payableAmount);

		if (dao.updateWaybillTotals(id, payableAmount, receiveAmount, profitAmount, now) == 0)
		{
			throw std::runtime_error("waybill amount update failed");
		}

		session->commitTransaction();

		auto result = WaybillCostResultDTO::createShared();
		result->waybillId = static_cast<v_uint64>(id);
		result->payableAmount = payableAmount;
		result->receiveAmount = receiveAmount;
		result->profitAmount = profitAmount;
		result->message = "cost amount updated";
		return result;
	}
	catch (...)
	{
		session->rollbackTransaction();
		throw;
	}
}
