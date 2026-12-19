/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yiqi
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
#include "DriverProfileService.h"
#include "service/ServiceSupport.h"
#include "dao/driver/DriverDAO.h"
#include "dao/driver/profile/DriverTaxRegisterDAO.h"
#include "id/SnowFlake.h"

namespace
{
    bool isMasked(const oatpp::String& value)
    {
        return value && value->find('*') != std::string::npos;
    }
}

DriverDTO::Wrapper DriverProfileService::queryProfile(const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!service_support::resolveDriver(payload, actor))
        return nullptr;
    auto driver = DriverDAO().queryById(actor.actorId, actor.enterpriseId);
    if (!driver) return nullptr;
    auto tax = DriverTaxRegisterDAO().queryByDriverId(actor.actorId);
    auto dto = DriverDTO::createShared();
    dto->driver_id = std::to_string(driver->getDriverId());
    dto->telephone = driver->getTelephone();
    dto->driver_name = driver->getDriverName();
    dto->photo = driver->getPhoto();
    dto->id_card_front_pic = driver->getIdCardFrontPic();
    dto->id_card_back_pic = driver->getIdCardBackPic();
    dto->driving_license = service_support::maskMiddle(driver->getDrivingLicense(), 6, 4);
    dto->home_address = driver->getHomeAddress();
    dto->id_card_effective_start_date = driver->getIdCardEffectiveStartDate();
    dto->id_card_effective_end_date = driver->getIdCardEffectiveEndDate();
    dto->id_card_endless_flag = driver->getIdCardEndlessFlag();
    dto->driving_license_front_pic = driver->getDrivingLicenseFrontPic();
    dto->driving_license_back_pic = driver->getDrivingLicenseBackPic();
    dto->driving_license_no = service_support::maskMiddle(driver->getDrivingLicenseNo(), 4, 4);
    dto->vehicle_class = driver->getVehicleClass();
    dto->issuing_organizations = driver->getIssuingOrganizations();
    dto->license_first_get_date = driver->getLicenseFirstGetDate();
    dto->valid_period_from = driver->getValidPeriodFrom();
    dto->valid_period_to = driver->getValidPeriodTo();
    dto->driving_license_endless_flag = driver->getDrivingLicenseEndlessFlag();
    dto->qualification_certificate_pic = driver->getQualificationCertificatePic();
    dto->qualification_certificate = driver->getQualificationCertificate();
    dto->qualification_certificate_start_date = driver->getQualificationCertificateStartDate();
    dto->qualification_certificate_end_date = driver->getQualificationCertificateEndDate();
    if (tax)
    {
        dto->tax_name = tax->getName();
        dto->tax_id_card = service_support::maskMiddle(tax->getIdCard(), 6, 4);
        dto->tax_phone = service_support::maskPhone(tax->getPhone());
        dto->tax_address = tax->getAddress();
        dto->tax_id_card_front_attachment = tax->getIdCardFrontAttachment();
    }
    return dto;
}

bool DriverProfileService::updateProfile(const DriverUpdateDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveDriver(payload, actor))
        return false;
    auto existing = DriverDAO().queryById(actor.actorId, actor.enterpriseId);
    if (!existing) return false;

    DriverDO driver;
    driver.setDriverId(actor.actorId);
    if (dto->telephone) driver.setTelephone(dto->telephone);
    if (dto->driver_name) driver.setDriverName(dto->driver_name);
    if (dto->photo) driver.setPhoto(dto->photo);
    if (dto->id_card_front_pic) driver.setIdCardFrontPic(dto->id_card_front_pic);
    if (dto->id_card_back_pic) driver.setIdCardBackPic(dto->id_card_back_pic);
    if (dto->driving_license && !isMasked(dto->driving_license)) driver.setDrivingLicense(dto->driving_license);
    if (dto->home_address) driver.setHomeAddress(dto->home_address);
    if (dto->id_card_effective_start_date) driver.setIdCardEffectiveStartDate(dto->id_card_effective_start_date);
    if (dto->id_card_effective_end_date) driver.setIdCardEffectiveEndDate(dto->id_card_effective_end_date);
    if (dto->id_card_endless_flag) driver.setIdCardEndlessFlag(dto->id_card_endless_flag.getValue(false));
    if (dto->driving_license_front_pic) driver.setDrivingLicenseFrontPic(dto->driving_license_front_pic);
    if (dto->driving_license_back_pic) driver.setDrivingLicenseBackPic(dto->driving_license_back_pic);
    if (dto->driving_license_no && !isMasked(dto->driving_license_no)) driver.setDrivingLicenseNo(dto->driving_license_no);
    if (dto->vehicle_class) driver.setVehicleClass(dto->vehicle_class);
    if (dto->issuing_organizations) driver.setIssuingOrganizations(dto->issuing_organizations);
    if (dto->license_first_get_date) driver.setLicenseFirstGetDate(dto->license_first_get_date);
    if (dto->valid_period_from) driver.setValidPeriodFrom(dto->valid_period_from);
    if (dto->valid_period_to) driver.setValidPeriodTo(dto->valid_period_to);
    if (dto->driving_license_endless_flag) driver.setDrivingLicenseEndlessFlag(dto->driving_license_endless_flag.getValue(false));
    if (dto->qualification_certificate_pic) driver.setQualificationCertificatePic(dto->qualification_certificate_pic);
    if (dto->qualification_certificate) driver.setQualificationCertificate(dto->qualification_certificate);
    if (dto->qualification_certificate_start_date) driver.setQualificationCertificateStartDate(dto->qualification_certificate_start_date);
    if (dto->qualification_certificate_end_date) driver.setQualificationCertificateEndDate(dto->qualification_certificate_end_date);
    driver.setUpdateUserId(actor.actorId);
    driver.setUpdateUserName(actor.actualName);
    driver.setUpdateTime(service_support::now());

    DriverDAO driverDao;
    auto session = driverDao.getSqlSession();
    driverDao.setAutoRelease(false);
    session->beginTransaction();
    try
    {
        if (driverDao.update(driver) < 0)
            throw std::runtime_error("driver update failed");
        DriverTaxRegisterDAO taxDao;
        taxDao.setSqlSession(session);
        taxDao.setAutoRelease(false);
        auto tax = taxDao.queryByDriverId(actor.actorId);
        DriverTaxRegisterDO taxData;
        bool taxChanged = false;
        if (dto->tax_name) { taxData.setName(dto->tax_name); taxChanged = true; }
        if (dto->tax_id_card && !isMasked(dto->tax_id_card)) { taxData.setIdCard(dto->tax_id_card); taxChanged = true; }
        if (dto->tax_phone && !isMasked(dto->tax_phone)) { taxData.setPhone(dto->tax_phone); taxChanged = true; }
        if (dto->tax_address) { taxData.setAddress(dto->tax_address); taxChanged = true; }
        if (dto->tax_id_card_front_attachment)
        {
            taxData.setIdCardFrontAttachment(dto->tax_id_card_front_attachment);
            taxChanged = true;
        }
        if (tax && taxChanged)
        {
            taxData.setBankId(tax->getBankId());
            taxData.setDriverId(actor.actorId);
            taxData.setUpdateTime(service_support::now());
            if (taxDao.update(taxData) < 0)
                throw std::runtime_error("driver tax update failed");
        }
        else if (!tax && taxChanged)
        {
            taxData.setBankId(static_cast<int64_t>(SnowFlake::getInstance()->nextId()));
            taxData.setDriverId(actor.actorId);
            taxData.setCreateTime(service_support::now());
            taxData.setUpdateTime(service_support::now());
            if (taxDao.insert(taxData) != 1)
                throw std::runtime_error("driver tax insert failed");
        }
        session->commitTransaction();
    }
    catch (...)
    {
        session->rollbackTransaction();
        delete session;
        return false;
    }
    delete session;
    return true;
}
