#include "stdafx.h"
#include "WaybillService.h"
#include "../../dao/waybill/WaybillDAO.h"
#include <string>


// 运单列表（条件 + 分页）
WaybillPageDTO::Wrapper WaybillService::listAll(const WaybillListQuery::Wrapper& query, int64_t enterpriseId)
{
	auto pages = WaybillPageDTO::createShared();
	if (!query)
	{
		return pages;
	}

	// 先确定分页参数，保证总页数与实际取数的偏移量一致
	const uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
	const uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
	pages->pageIndex = pageIndex;
	pages->pageSize = pageSize;

	// 没有企业范围就取不到任何数据
	if (enterpriseId <= 0)
	{
		return pages;
	}

	WaybillDAO dao;
	const uint64_t total = dao.count(query, enterpriseId);
	if (total <= 0)
	{
		return pages;
	}
	pages->total = static_cast<int64_t>(total);
	pages->calcPages();

	const uint64_t offset = (pageIndex - 1) * pageSize;
	for (auto& row : dao.selectWithPage(query, enterpriseId, offset, pageSize))
	{
		auto dto = WaybillListDTO::createShared();
		dto->waybillId = row->waybillId;
		dto->waybillNumber = row->waybillNumber;
		dto->waybillStatus = row->waybillStatus;
		dto->auditStatus = row->auditStatus;
		dto->orderId = row->orderId;
		dto->shipperId = row->shipperId;
		dto->shipperName = row->shipperName;
		dto->enterpriseId = row->enterpriseId;
		dto->orderType = row->orderType;
		dto->driverId = row->driverId;
		dto->driverName = row->driverName;
		dto->driverTelephone = row->driverTelephone;
		dto->vehicleId = row->vehicleId;
		dto->vehicleNumber = row->vehicleNumber;
		dto->fleetId = row->fleetId;
		dto->fleetName = row->fleetName;
		dto->receiveAmount = row->receiveAmount;
		dto->payableAmount = row->payableAmount;
		dto->salaryAmount = row->salaryAmount;
		dto->carCostAmount = row->carCostAmount;
		dto->paidAmount = row->paidAmount;
		dto->profitAmount = row->profitAmount;
		dto->payStatus = row->payStatus;
		dto->settleType = row->settleType;
		dto->settleMode = row->settleMode;
		dto->routeName = row->routeName;
		dto->distance = row->distance;
		dto->loadTime = row->loadTime;
		dto->unloadTime = row->unloadTime;
		dto->completeTime = row->completeTime;
		dto->createUserName = row->createUserName;
		dto->createTime = row->createTime;
		dto->updateTime = row->updateTime;
		pages->addData(dto);
	}
	return pages;
}


CompleteWaybillVO::Wrapper WaybillService::completeWaybill(
	const CompleteWaybillDTO::Wrapper& dto, int64_t enterpriseId, std::string& message)
{
	if (!dto || !dto->waybillId || dto->waybillId.getValue(0) == 0)
	{
		message = ZH_WORDS_GETTER("waybill.error.waybillIdEmpty");
		return nullptr;
	}
	const int64_t waybillId = static_cast<int64_t>(dto->waybillId.getValue(0));

	if (!dto->completeTime || dto->completeTime->empty())
	{
		message = ZH_WORDS_GETTER("waybill.error.completeTimeEmpty");
		return nullptr;
	}

	WaybillDAO dao;
	auto waybill = dao.selectWaybill(waybillId, enterpriseId);
	if (!waybill)
	{
		message = ZH_WORDS_GETTER("waybill.error.waybillNotFound");
		return nullptr;
	}
	if (waybill->getWaybillStatus() == 50)
	{
		message = ZH_WORDS_GETTER("waybill.error.voidedFinish");
		return nullptr;
	}
	if (waybill->getWaybillStatus() == 30)
	{
		message = ZH_WORDS_GETTER("waybill.error.completedFinish");
		return nullptr;
	}
	if (waybill->getWaybillStatus() != 20)
	{
		message = ZH_WORDS_GETTER("waybill.error.statusInvalidFinish");
		return nullptr;
	}

	std::string completeTime = dto->completeTime->c_str();
	for (auto& c : completeTime)
	{
		if (c == '.' || c == '/') c = '-';
		else if (c == 'T') c = ' ';
	}

	// t_waybill_path.type = 3 表示卸货
	if (dao.countPathByType(std::to_string(waybillId), 3) <= 0)
	{
		message = ZH_WORDS_GETTER("waybill.error.noUnloadPath");
		return nullptr;
	}

	if (!dao.finishWaybill(waybillId, enterpriseId, completeTime))
	{
		message = ZH_WORDS_GETTER("waybill.error.finishFailed");
		return nullptr;
	}

	auto vo = CompleteWaybillVO::createShared();
	vo->waybillId = static_cast<v_uint64>(waybillId);
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->waybillStatus = 30;
	vo->completeTime = completeTime;
	return vo;
}
