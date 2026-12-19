/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/
#include "stdafx.h"
#include "WaybillLoadController.h"
#include "service/waybill/WaybillLoadService.h"

WaybillLoadVO::Wrapper WaybillLoadController::execModifyLoad(const WaybillLoadDTO::Wrapper& dto)
{
	// Step 1: validate the payload, return the unified error response when invalid
	auto errMsg = dto->validate();
	if (!errMsg.empty())
	{
		auto vo = WaybillLoadVO::createShared();
		vo->init(nullptr, ResultStatus(errMsg, 9995));
		return vo;
	}

	// Step 2: run the business rules through the service layer
	WaybillLoadInput input;
	input.waybillId = dto->waybillId ? *dto->waybillId : 0;
	input.type = dto->type ? *dto->type : 0;
	input.attachment = dto->attachment ? dto->attachment->c_str() : "";
	input.sceneAttachment = dto->sceneAttachment ? dto->sceneAttachment->c_str() : "";
	input.poundListAttachment = dto->poundListAttachment ? dto->poundListAttachment->c_str() : "";
	input.hasPoundQuantity = dto->poundQuantity != nullptr;
	if (input.hasPoundQuantity)
	{
		input.poundQuantity = *dto->poundQuantity;
	}
	input.hasLocation = dto->latitude != nullptr && dto->longitude != nullptr;
	if (input.hasLocation)
	{
		input.location = dto->location ? dto->location->c_str() : "";
		input.latitude = *dto->latitude;
		input.longitude = *dto->longitude;
	}

	errMsg = WaybillLoadService::modify(input);
	if (!errMsg.empty())
	{
		auto errorVo = WaybillLoadVO::createShared();
		errorVo->init(nullptr, ResultStatus(errMsg, 9999));
		return errorVo;
	}

	auto vo = WaybillLoadVO::createShared();
	auto data = WaybillLoadDTO::createShared();
	data->waybillId = input.waybillId;
	data->type = static_cast<v_int8>(input.type);
	data->attachment = input.attachment.c_str();
	data->sceneAttachment = input.sceneAttachment.c_str();
	data->poundListAttachment = input.poundListAttachment.c_str();
	if (input.hasPoundQuantity) data->poundQuantity = input.poundQuantity;
	if (input.hasLocation)
	{
		data->location = input.location.c_str();
		data->latitude = input.latitude;
		data->longitude = input.longitude;
	}
	data->loadTime = dto->loadTime;
	vo->success(data);
	return vo;
}

WaybillLoadVO::Wrapper WaybillLoadController::exampleModifyLoad()
{
	auto vo = WaybillLoadVO::createShared();
	auto data = WaybillLoadDTO::createShared();
	data->waybillId = 1001;
	data->type = 1;
	data->attachment = "voucher-20261122.png";
	data->sceneAttachment = "scene-20261122.png";
	data->poundListAttachment = "pound-20261122.png";
	data->poundQuantity = 12.5;
	data->location = "Hangzhou Yuhang WenYi West Road";
	data->latitude = 30.28;
	data->longitude = 120.01;
	data->loadTime = 1763712000;
	vo->success(data);
	return vo;
}