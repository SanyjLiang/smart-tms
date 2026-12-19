/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#include "stdafx.h"
#include "WaybillLeadSealController.h"
#include "service/waybill/WaybillLeadSealService.h"

WaybillLeadSealVO::Wrapper WaybillLeadSealController::execModifyLeadSeal(const WaybillLeadSealDTO::Wrapper& dto)
{
	// Step 1: validate the payload, return the unified error response when invalid
	auto errMsg = dto ? dto->validate() : "Missing body";
	if (!errMsg.empty())
	{
		auto vo = WaybillLeadSealVO::createShared();
		vo->init(nullptr, ResultStatus(errMsg, 9995));
		return vo;
	}

	// Step 2: run the business rules through the service layer
	const std::int64_t waybillId = dto->waybillId ? *dto->waybillId : 0;
	const std::string leadSealNumber = dto->leadSealNumber ? dto->leadSealNumber->c_str() : "";
	const std::string previousLeadSealNumber = dto->previousLeadSealNumber ? dto->previousLeadSealNumber->c_str() : "";

	std::string updateTime;
	errMsg = WaybillLeadSealService::modify(waybillId, leadSealNumber, previousLeadSealNumber, updateTime);
	if (!errMsg.empty())
	{
		auto errorVo = WaybillLeadSealVO::createShared();
		errorVo->init(nullptr, ResultStatus(errMsg, 9999));
		return errorVo;
	}

	auto vo = WaybillLeadSealVO::createShared();
	auto data = LeadSealResultDTO::createShared();
	data->waybillId = waybillId;
	data->leadSealNumber = leadSealNumber.c_str();
	data->updateTime = updateTime;
	vo->success(data);
	return vo;
}

WaybillLeadSealVO::Wrapper WaybillLeadSealController::exampleModifyLeadSeal()
{
	auto vo = WaybillLeadSealVO::createShared();
	auto data = LeadSealResultDTO::createShared();
	data->waybillId = 1001;
	data->leadSealNumber = "SF202611220001";
	data->updateTime = "2026-12-01 12:00:00";
	vo->success(data);
	return vo;
}