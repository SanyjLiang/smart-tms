#include "stdafx.h"
#include "WaybillCostService.h"
#include "SimpleDateTimeFormat.h"
#include "dao/waybill/WaybillDAO.h"

#include <cmath>
#include <list>
#include <stdexcept>
#include <string>

namespace
{
	template<class Row>
	double sumAmount(const std::list<std::shared_ptr<Row>>& rows,
		double (Row::* getAmount)() const)
	{
		double total = 0.0;
		for (const auto& row : rows) total += ((*row).*getAmount)();
		return total;
	}
	double roundMoney(double v) { return std::round(v * 100.0) / 100.0; }

	void validateAmount(double amount)
	{
		if (amount < 0.0)
			throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.costAmountInvalid"));
	}
}

WaybillCostSummaryDTO::Wrapper WaybillCostService::queryCost(
	uint64_t waybillId, int64_t enterpriseId)
{
	if (enterpriseId <= 0)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.systemError"));
	if (waybillId == 0)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.waybillIdEmpty"));

	const int64_t id = static_cast<int64_t>(waybillId);

	WaybillDAO dao;
	if (!dao.existsWaybill(id, enterpriseId))
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.waybillNotFound"));

	const auto costs = dao.selectPayableCosts(id);
	const auto receiveCosts = dao.selectReceiveCosts(id);

	auto data = WaybillCostSummaryDTO::createShared();
	data->waybillId = static_cast<v_uint64>(waybillId);
	data->costList = oatpp::List<WaybillCostDTO::Wrapper>::createShared();
	data->receiveCostList = oatpp::List<WaybillReceiveCostDTO::Wrapper>::createShared();

	for (const auto& row : costs)
	{
		auto item = WaybillCostDTO::createShared();
		item->waybillCostId = static_cast<v_uint64>(row->getWaybillCostId());
		item->waybillId = static_cast<v_uint64>(row->getWaybillId());
		item->costItemId = static_cast<v_uint64>(row->getCostItemId());
		item->costItemType = row->getCostItemType();
		item->costItemCategory = row->getCostItemCategory();
		item->costItemName = row->getCostItemName();
		item->costAmount = row->getCostAmount();
		item->paidCostAmount = row->getPaidCostAmount();
		item->remark = row->getRemark();
		item->createTime = row->getCreateTime();
		item->updateTime = row->getUpdateTime();
		data->costList->push_back(item);
	}

	for (const auto& row : receiveCosts)
	{
		auto item = WaybillReceiveCostDTO::createShared();
		item->waybillReceiveCostId = static_cast<v_uint64>(row->getWaybillReceiveCostId());
		item->waybillId = static_cast<v_uint64>(row->getWaybillId());
		item->costItemId = static_cast<v_uint64>(row->getCostItemId());
		item->costItemType = row->getCostItemType();
		item->costItemCategory = row->getCostItemCategory();
		item->costItemName = row->getCostItemName();
		item->costAmount = row->getCostAmount();
		item->remark = row->getRemark();
		item->createTime = row->getCreateTime();
		item->updateTime = row->getUpdateTime();
		data->receiveCostList->push_back(item);
	}

	const double payable = roundMoney(sumAmount<WaybillCostDO>(costs, &WaybillCostDO::getCostAmount));
	const double paid = roundMoney(sumAmount<WaybillCostDO>(costs, &WaybillCostDO::getPaidCostAmount));
	const double receive = roundMoney(sumAmount<WaybillReceiveCostDO>(receiveCosts, &WaybillReceiveCostDO::getCostAmount));

	data->payableAmount = payable;
	data->paidAmount = paid;
	data->receiveAmount = receive;
	data->profitAmount = roundMoney(receive - payable);
	return data;
}

WaybillCostResultDTO::Wrapper WaybillCostService::modifyCosts(
	const WaybillCostUpdateDTO::Wrapper& dto, int64_t enterpriseId)
{
	if (!dto)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.paramsEmpty"));
	if (!dto->waybillId || dto->waybillId.getValue(0) == 0)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.waybillIdEmpty"));
	if (enterpriseId <= 0)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.systemError"));

	const bool hasCosts = dto->costItemList && !dto->costItemList->empty();
	const bool hasReceive = dto->receiveCostItemList && !dto->receiveCostItemList->empty();
	if (!hasCosts && !hasReceive)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.costItemsEmpty"));

	const int64_t id = static_cast<int64_t>(dto->waybillId.getValue(0));
	WaybillDAO dao;
	auto waybill = dao.selectWaybill(id, enterpriseId);
	if (!waybill)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.waybillNotFound"));
	if (waybill->getWaybillStatus() == 50)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.voidedModify"));
	if (waybill->getWaybillStatus() == 30)
		throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.completedModify"));

	const std::string now = SimpleDateTimeFormat::format();

	dao.beginTransaction();
	try
	{
		if (hasCosts)
		{
			for (const auto& item : *dto->costItemList)
			{
				if (!item || !item->waybillCostId || item->waybillCostId.getValue(0) == 0)
					throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.costItemIdEmpty"));
				const double amount = item->costAmount.getValue(0);
				validateAmount(amount);

				int affected = dao.updateCostItem(id,
					static_cast<int64_t>(item->waybillCostId.getValue(0)),
					amount, item->remark.getValue(""), now);
				if (affected == 0)
					throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.costItemTypeMismatch"));
			}
		}

		if (hasReceive)
		{
			for (const auto& item : *dto->receiveCostItemList)
			{
				if (!item || !item->waybillReceiveCostId || item->waybillReceiveCostId.getValue(0) == 0)
					throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.costItemIdEmpty"));
				const double amount = item->costAmount.getValue(0);
				validateAmount(amount);

				int affected = dao.updateReceiveCostItem(id,
					static_cast<int64_t>(item->waybillReceiveCostId.getValue(0)),
					amount, item->remark.getValue(""), now);
				if (affected == 0)
					throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.costItemTypeMismatch"));
			}
		}

		const auto costs = dao.selectPayableCosts(id);
		const auto receiveCosts = dao.selectReceiveCosts(id);
		const double payable = roundMoney(sumAmount<WaybillCostDO>(costs, &WaybillCostDO::getCostAmount));
		const double receive = roundMoney(sumAmount<WaybillReceiveCostDO>(receiveCosts, &WaybillReceiveCostDO::getCostAmount));
		const double profit = roundMoney(receive - payable);

		if (dao.updateWaybillTotals(id, payable, receive, profit, now) == 0)
			throw std::runtime_error(ZH_WORDS_GETTER("waybill.error.modifyFailed"));

		dao.commitTransaction();

		auto result = WaybillCostResultDTO::createShared();
		result->waybillId = static_cast<v_uint64>(id);
		result->payableAmount = payable;
		result->receiveAmount = receive;
		result->profitAmount = profit;
		result->message = "cost amount updated";
		return result;
	}
	catch (...)
	{
		dao.rollbackTransaction();
		throw;
	}
}
