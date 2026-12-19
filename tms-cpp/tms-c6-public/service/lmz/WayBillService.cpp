#include "stdafx.h"
#include <cstdio>
#include "WayBillService.h"
#include "dao/lmz/WayBill/WayBillDAO.h"

GetWaybillDetailDTO::Wrapper WayBillService::GetWaybillDetail(long long waybillId)
{
	WayBillDAO dao;
	auto rows = dao.GetWayBillDetailById(waybillId);
	if (rows.empty())
	{
		return nullptr;
	}

	const auto& row = rows.front();
	auto dto = GetWaybillDetailDTO::createShared();
	dto->waybillId = row.getWaybillId();
	dto->orderId = row.getOrderId();
	dto->shipperName = row.getShipperName();
	dto->businessTime = row.getBusinessTime();
	dto->settlementMethod = row.getSettleMode();
	dto->settlementType = row.getSettleType();
	dto->driverName = row.getDriverName();
	dto->vehicleNo = row.getVehicleNo();
	dto->auditStatus = row.getAuditStatus();
	dto->waybillStatus = row.getWaybillStatus();
	dto->loadingPlace = row.getLoadingPlace();
	dto->unloadingPlace = row.getUnloadingPlace();

	// Keep two decimals, the column is decimal(20,4) and money is shown as text
	char amount[64] = { 0 };
	std::snprintf(amount, sizeof(amount), "%.2f", row.getWaybillAmount());
	dto->waybillAmount = amount;

	dto->createUser = row.getCreateUser();
	// t_waybill has no dispatcher column yet, keep the field empty for the front end
	dto->dispatcher = "";
	dto->createTime = row.getCreateTime();
	return dto;
}

oatpp::List<GetLoadingUnloadingListDTO::Wrapper> WayBillService::GetLoadingUnloading(long long waybillId)
{
	WayBillDAO dao;

	// The path table stores the waybill number, so the number is resolved first.
	// An empty number means the waybill does not exist.
	string waybillNumber = dao.GetWaybillNumberById(waybillId);
	if (waybillNumber.empty())
	{
		return nullptr;
	}

	auto rows = oatpp::List<GetLoadingUnloadingListDTO::Wrapper>::createShared();
	for (auto& row : dao.GetLoadingUnloadingByNumber(waybillNumber))
	{
		auto dto = GetLoadingUnloadingListDTO::createShared();
		dto->loadingunloadingId = row.getPathId();
		dto->type = row.getType();
		dto->address = row.getAddress();
		dto->contactName = row.getContactName();
		dto->contactPhone = row.getContactPhone();
		dto->updateTime = row.getUpdateTime();
		rows->push_back(dto);
	}
	return rows;
}