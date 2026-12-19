/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
 @Date: 2026/11/28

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
#include "WaybillVoucherModifyService.h"
#include "service/ServiceSupport.h"
#include "dao/common/waybill/WaybillDAO.h"
#include "dao/common/waybill/WaybillVoucherDAO.h"
#include "service/common/waybill/WaybillVoucherService.h"

WaybillVoucherDTO::Wrapper WaybillVoucherModifyService::modifyVoucher(const WaybillVoucherModifyDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveActor(payload, actor)) return nullptr;
    auto voucher = WaybillVoucherDAO().queryById(dto->voucherId.getValue(0));
    if (!voucher) return nullptr;
    auto waybill = WaybillDAO().queryById(voucher->getWaybillId(), actor.enterpriseId);
    if (!waybill) return nullptr;
    if (service_support::isDriver(actor) && waybill->getDriverId() != actor.actorId) return nullptr;
    if (waybill->getWaybillStatus() == 50) return nullptr;

    const bool changed =
        (dto->type && dto->type.getValue(1) != voucher->getType()) ||
        (dto->attachment && dto->attachment.getValue({}) != voucher->getAttachment()) ||
        (dto->sceneAttachment && dto->sceneAttachment.getValue({}) != voucher->getSceneAttachment()) ||
        (dto->poundListAttachment && dto->poundListAttachment.getValue({}) != voucher->getPoundListAttachment()) ||
        (dto->location && dto->location.getValue({}) != voucher->getLocation()) ||
        (dto->longitude && dto->longitude.getValue(0) != voucher->getLongitude()) ||
        (dto->latitude && dto->latitude.getValue(0) != voucher->getLatitude());
    if (!changed) return WaybillVoucherService::toDTO(voucher);

    WaybillVoucherDO data;
    data.setWaybillVoucherId(voucher->getWaybillVoucherId());
    if (dto->type) data.setType(dto->type.getValue(1));
    if (dto->attachment) data.setAttachment(dto->attachment.getValue({}));
    if (dto->sceneAttachment) data.setSceneAttachment(dto->sceneAttachment.getValue({}));
    if (dto->poundListAttachment) data.setPoundListAttachment(dto->poundListAttachment.getValue({}));
    if (dto->location) data.setLocation(dto->location.getValue({}));
    if (dto->longitude) data.setLongitude(dto->longitude.getValue(0));
    if (dto->latitude) data.setLatitude(dto->latitude.getValue(0));
    WaybillVoucherDAO dao;
    if (dao.update(data) != 1) return nullptr;
    return WaybillVoucherService::toDTO(WaybillVoucherDAO().queryById(voucher->getWaybillVoucherId()));
}