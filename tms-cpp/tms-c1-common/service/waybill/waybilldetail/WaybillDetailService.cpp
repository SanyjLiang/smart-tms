#include "stdafx.h"
#include "WaybillDetailService.h"
#include "dao/waybill/waybilldetail/WaybillDetailDAO.h"

#include <stdexcept>

// Query the waybill detail
WaybillDTO::Wrapper WaybillDetailService::getDetail(const WaybillQuery::Wrapper& waybillQuery)
{
	// Load the base information of the waybill
	WaybillDeatailDAO dao;
	auto baseInfo = dao.selectWaybillInfoWithCondition(waybillQuery);
	if (!baseInfo)
	{
		throw std::runtime_error("waybill not found");
	}

	// Fill the response payload, only the contract fields are returned
	auto resDto = WaybillDTO::createShared();
	resDto->waybillId = oatpp::UInt64(static_cast<uint64_t>(baseInfo->getWaybillId()));
	resDto->waybillNumber = baseInfo->getWaybillNumber();
	resDto->waybillStatus = baseInfo->getWaybillStatus();
	resDto->routeName = baseInfo->getRouteName();
	resDto->leadSealNumber = baseInfo->getLeadSealNumber();
	resDto->driverName = baseInfo->getDriverName();
	resDto->vehicleNumber = baseInfo->getVehicleNumber();

	return resDto;
}
