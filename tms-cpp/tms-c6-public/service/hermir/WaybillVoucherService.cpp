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
#include "WaybillVoucherService.h"
#include "dao/hermir/WaybillVoucherDAO.h"
#include "dao/hermir/ReadQuery.h"

WaybillVoucherDTO::Wrapper WaybillVoucherService::getById(std::int64_t id)
{
	if (id <= 0) throw std::invalid_argument("Invalid voucher id");
	hermir::requireDatabase();
	WaybillVoucherDAO dao;
	const auto data = dao.selectById(id);
	if (!data) return nullptr;
	auto dto = WaybillVoucherDTO::createShared();
	dto->waybillVoucherId = data->getWaybillVoucherId();
	dto->waybillId = nullptr;
	dto->type = nullptr;
	dto->attachment = nullptr;
	dto->sceneAttachment = nullptr;
	dto->poundListAttachment = nullptr;
	dto->location = nullptr;
	dto->longitude = nullptr;
	dto->latitude = nullptr;
	dto->createTime = nullptr;
	dto->poundListQuantity = nullptr;
	if (data->getWaybillIdPtr()) dto->waybillId = data->getWaybillId();
	if (data->getTypePtr()) dto->type = data->getType();
	if (data->getAttachmentPtr()) dto->attachment = data->getAttachment();
	if (data->getSceneAttachmentPtr()) dto->sceneAttachment = data->getSceneAttachment();
	if (data->getPoundListAttachmentPtr()) dto->poundListAttachment = data->getPoundListAttachment();
	if (data->getLocationPtr()) dto->location = data->getLocation();
	if (data->getLongitudePtr()) dto->longitude = std::stod(data->getLongitude());
	if (data->getLatitudePtr()) dto->latitude = std::stod(data->getLatitude());
	if (data->getCreateTimePtr()) dto->createTime = data->getCreateTime();
	return dto;
}
