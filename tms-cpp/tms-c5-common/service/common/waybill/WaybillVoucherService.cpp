/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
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
#include "WaybillVoucherService.h"
#include "service/ServiceSupport.h"
#include "dao/common/waybill/WaybillDAO.h"
#include "dao/common/waybill/WaybillVoucherDAO.h"
#include "id/SnowFlake.h"

namespace
{
    std::string typeName(int type)
    {
        if (type == 1) return "Loading";
        if (type == 2) return "Unloading";
        if (type == 101) return "Container loading";
        return "Container unloading";
    }

}

WaybillVoucherDTO::Wrapper WaybillVoucherService::toDTO(const PtrWaybillVoucherDO& item)
{
    auto dto = WaybillVoucherDTO::createShared();
    dto->voucherId = item->getWaybillVoucherId();
    dto->waybillId = item->getWaybillId();
    dto->type = item->getType();
    dto->attachment = item->getAttachment();
    dto->sceneAttachment = item->getSceneAttachment();
    dto->poundListAttachment = item->getPoundListAttachment();
    dto->location = item->getLocation();
    dto->longitude = item->getLongitude();
    dto->latitude = item->getLatitude();
    dto->adcode = item->getAdcode();
    dto->operateTime = item->getCreateTime();
    dto->typeName = typeName(item->getType());
    dto->createUserId = item->getCreateUserId();
    dto->createUserName = item->getCreateUserName();
    dto->createUserType = item->getCreateUserType();
    dto->createUserTypeDesc = item->getCreateUserTypeDesc();
    return dto;
}

WaybillVoucherPageDTO::Wrapper WaybillVoucherService::queryPage(const WaybillVoucherQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto page = WaybillVoucherPageDTO::createShared();
    service_support::ActorContext actor;
    if (!query || !service_support::resolveActor(payload, actor)) return page;
    auto waybill = WaybillDAO().queryById(query->waybillId.getValue(0), actor.enterpriseId);
    if (!waybill || (service_support::isDriver(actor) && waybill->getDriverId() != actor.actorId)) return page;
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    WaybillVoucherDAO dao;
    page->total = dao.countPage(query);
    if (page->total.getValue(0) > 0)
        for (auto& item : dao.selectPage(query)) page->addData(toDTO(item));
    page->calcPages();
    return page;
}

WaybillVoucherDTO::Wrapper WaybillVoucherService::queryDetail(const WaybillVoucherDetailQuery::Wrapper& query, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!query || !service_support::resolveActor(payload, actor)) return nullptr;
    auto item = WaybillVoucherDAO().queryById(query->voucherId.getValue(0));
    if (!item) return nullptr;
    auto waybill = WaybillDAO().queryById(item->getWaybillId(), actor.enterpriseId);
    if (!waybill || (service_support::isDriver(actor) && waybill->getDriverId() != actor.actorId)) return nullptr;
    return toDTO(item);
}

WaybillVoucherDTO::Wrapper WaybillVoucherService::addVoucher(const WaybillVoucherAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveActor(payload, actor)) return nullptr;
    auto waybill = WaybillDAO().queryById(dto->waybillId.getValue(0), actor.enterpriseId);
    if (!waybill) return nullptr;
    if (service_support::isDriver(actor) && waybill->getDriverId() != actor.actorId) return nullptr;
    if (waybill->getWaybillStatus() != 20) return nullptr;

    WaybillVoucherDO data;
    data.setWaybillVoucherId(static_cast<int64_t>(SnowFlake::getInstance()->nextId()));
    data.setWaybillId(dto->waybillId.getValue(0));
    data.setType(dto->type.getValue(1));
    data.setAttachment(dto->attachment);
    data.setSceneAttachment(dto->sceneAttachment);
    data.setPoundListAttachment(dto->poundListAttachment);
    data.setLocation(dto->location);
    data.setLongitude(dto->longitude.getValue(0));
    data.setLatitude(dto->latitude.getValue(0));
    data.setAdcode(dto->adcode);
    data.setCreateUserId(actor.actorId);
    data.setCreateUserName(actor.actualName);
    data.setCreateUserType(actor.userType);
    data.setCreateUserTypeDesc(actor.userTypeDescription);
    const auto timestamp = dto->operateTime && !dto->operateTime->empty() ? dto->operateTime.getValue({}) : service_support::now();
    data.setCreateTime(timestamp);
    WaybillVoucherDAO dao;
    auto session = dao.getSqlSession();
    dao.setAutoRelease(false);
    session->beginTransaction();
    try
    {
        if (dao.insert(data) != 1)
            throw std::runtime_error("voucher insert failed");
        WaybillDAO waybillDao;
        waybillDao.setSqlSession(session);
        waybillDao.setAutoRelease(false);
        if (waybillDao.updateVoucherTime(data.getWaybillId(), actor.enterpriseId, data.getType(), timestamp) != 1)
            throw std::runtime_error("voucher time update failed");
        session->commitTransaction();
    }
    catch (...)
    {
        session->rollbackTransaction();
        delete session;
        return nullptr;
    }
    delete session;
    return toDTO(WaybillVoucherDAO().queryById(data.getWaybillVoucherId()));
}