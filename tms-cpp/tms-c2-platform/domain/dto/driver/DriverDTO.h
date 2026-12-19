#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/24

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

#ifndef _DRIVER_DTO_
#define _DRIVER_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include "domain/dto/driver/DriverVehicleDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver tax register sub object, mapped to table t_driver_tax_register.
 */
class DriverTaxRegisterDTO : public oatpp::DTO
{
	DTO_INIT(DriverTaxRegisterDTO, DTO);

	API_DTO_FIELD_DEFAULT(String, name, ZH_WORDS_GETTER("driver.tax.name"));
	API_DTO_FIELD_DEFAULT(String, idCard, ZH_WORDS_GETTER("driver.tax.id-card"));
	API_DTO_FIELD_DEFAULT(String, phone, ZH_WORDS_GETTER("driver.tax.phone"));
	API_DTO_FIELD_DEFAULT(String, address, ZH_WORDS_GETTER("driver.tax.address"));
	API_DTO_FIELD_DEFAULT(String, idCardFrontAttachment, ZH_WORDS_GETTER("driver.tax.id-card-front-attachment"));
};

/**
 * Driver bank sub object, mapped to table t_driver_bank.
 */
class DriverBankDTO : public oatpp::DTO
{
	DTO_INIT(DriverBankDTO, DTO);

	API_DTO_FIELD_DEFAULT(Int64, bankId, ZH_WORDS_GETTER("driver.bank.bank-id"));
	API_DTO_FIELD_DEFAULT(String, bankType, ZH_WORDS_GETTER("driver.bank.bank-type"));
	API_DTO_FIELD_DEFAULT(String, bankBranchName, ZH_WORDS_GETTER("driver.bank.bank-branch-name"));
	API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("driver.bank.account-name"));
	API_DTO_FIELD_DEFAULT(String, bankAccount, ZH_WORDS_GETTER("driver.bank.bank-account"));
	API_DTO_FIELD_DEFAULT(String, bankCardFrontAttachment, ZH_WORDS_GETTER("driver.bank.bank-card-front-attachment"));
	API_DTO_FIELD_DEFAULT(Boolean, taxpayerFlag, ZH_WORDS_GETTER("driver.bank.taxpayer-flag"));
	API_DTO_FIELD_DEFAULT(Boolean, defaultFlag, ZH_WORDS_GETTER("driver.bank.default-flag"));
};

/**
 * Driver base information, mapped to table t_driver.
 */
class DriverBaseDTO : public oatpp::DTO
{
	DTO_INIT(DriverBaseDTO, DTO);

	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("driver.field.driver-name"));
	API_DTO_FIELD_DEFAULT(String, telephone, ZH_WORDS_GETTER("driver.field.telephone"));
	API_DTO_FIELD_DEFAULT(String, drivingLicense, ZH_WORDS_GETTER("driver.field.driving-license"));
	API_DTO_FIELD_DEFAULT(String, shorthandCode, ZH_WORDS_GETTER("driver.field.shorthand-code"));
	API_DTO_FIELD_DEFAULT(Int32, businessMode, ZH_WORDS_GETTER("driver.field.business-mode"));
	API_DTO_FIELD_DEFAULT(String, emergencyContactName, ZH_WORDS_GETTER("driver.field.emergency-contact-name"));
	API_DTO_FIELD_DEFAULT(String, emergencyContactPhone, ZH_WORDS_GETTER("driver.field.emergency-contact-phone"));
	API_DTO_FIELD_DEFAULT(String, homeAddress, ZH_WORDS_GETTER("driver.field.home-address"));
	API_DTO_FIELD_DEFAULT(String, photo, ZH_WORDS_GETTER("driver.field.photo"));
	API_DTO_FIELD_DEFAULT(String, national, ZH_WORDS_GETTER("driver.field.national"));
	API_DTO_FIELD_DEFAULT(Int32, gender, ZH_WORDS_GETTER("driver.field.gender"));
	API_DTO_FIELD_DEFAULT(String, birthday, ZH_WORDS_GETTER("driver.field.birthday"));
	API_DTO_FIELD_DEFAULT(String, idCardFrontPic, ZH_WORDS_GETTER("driver.field.id-card-front-pic"));
	API_DTO_FIELD_DEFAULT(String, idCardBackPic, ZH_WORDS_GETTER("driver.field.id-card-back-pic"));
	API_DTO_FIELD_DEFAULT(String, issue, ZH_WORDS_GETTER("driver.field.issue"));
	API_DTO_FIELD_DEFAULT(Boolean, idCardEndlessFlag, ZH_WORDS_GETTER("driver.field.id-card-endless-flag"));
	API_DTO_FIELD_DEFAULT(String, idCardEffectiveStartDate, ZH_WORDS_GETTER("driver.field.id-card-effective-start-date"));
	API_DTO_FIELD_DEFAULT(String, idCardEffectiveEndDate, ZH_WORDS_GETTER("driver.field.id-card-effective-end-date"));
	API_DTO_FIELD_DEFAULT(String, drivingLicenseNo, ZH_WORDS_GETTER("driver.field.driving-license-no"));
	API_DTO_FIELD_DEFAULT(String, drivingLicenseFrontPic, ZH_WORDS_GETTER("driver.field.driving-license-front-pic"));
	API_DTO_FIELD_DEFAULT(String, drivingLicenseBackPic, ZH_WORDS_GETTER("driver.field.driving-license-back-pic"));
	API_DTO_FIELD_DEFAULT(String, licenseFirstGetDate, ZH_WORDS_GETTER("driver.field.license-first-get-date"));
	API_DTO_FIELD_DEFAULT(String, validPeriodFrom, ZH_WORDS_GETTER("driver.field.valid-period-from"));
	API_DTO_FIELD_DEFAULT(String, validPeriodTo, ZH_WORDS_GETTER("driver.field.valid-period-to"));
	API_DTO_FIELD_DEFAULT(Boolean, drivingLicenseEndlessFlag, ZH_WORDS_GETTER("driver.field.driving-license-endless-flag"));
	API_DTO_FIELD_DEFAULT(Int32, vehicleClass, ZH_WORDS_GETTER("driver.field.vehicle-class"));
	API_DTO_FIELD_DEFAULT(String, issuingOrganizations, ZH_WORDS_GETTER("driver.field.issuing-organizations"));
	API_DTO_FIELD_DEFAULT(String, qualificationCertificatePic, ZH_WORDS_GETTER("driver.field.qualification-certificate-pic"));
	API_DTO_FIELD_DEFAULT(String, qualificationCertificate, ZH_WORDS_GETTER("driver.field.qualification-certificate"));
	API_DTO_FIELD_DEFAULT(String, qualificationCertificateStartDate, ZH_WORDS_GETTER("driver.field.qualification-certificate-start-date"));
	API_DTO_FIELD_DEFAULT(String, qualificationCertificateEndDate, ZH_WORDS_GETTER("driver.field.qualification-certificate-end-date"));
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("driver.field.remark"));
	API_DTO_FIELD_DEFAULT(Int64, managerId, ZH_WORDS_GETTER("driver.field.manager-id"));
};

/**
 * Driver add request body.
 */
class DriverAddDTO : public DriverBaseDTO
{
	DTO_INIT(DriverAddDTO, DriverBaseDTO);

	API_DTO_FIELD_DEFAULT(List<DriverBankDTO::Wrapper>, bankList, ZH_WORDS_GETTER("driver.add.field.bank-list"));
	API_DTO_FIELD_DEFAULT(List<Int64>, vehicleIdList, ZH_WORDS_GETTER("driver.add.field.vehicle-id-list"));
	API_DTO_FIELD_DEFAULT(DriverTaxRegisterDTO::Wrapper, taxRegister, ZH_WORDS_GETTER("driver.add.field.tax-register"));
};

/**
 * Driver list row object.
 */
class DriverListDTO : public oatpp::DTO
{
	DTO_INIT(DriverListDTO, DTO);
	DTO_FIELD(List<DriverVehicleDTO::Wrapper>, driverVehicleList);

	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("driver.field.driver-id"));
	API_DTO_FIELD_DEFAULT(String, enterpriseName, ZH_WORDS_GETTER("driver.field.enterprise-name"));
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("driver.field.driver-name"));
	API_DTO_FIELD_DEFAULT(String, telephone, ZH_WORDS_GETTER("driver.field.telephone"));
	API_DTO_FIELD_DEFAULT(String, drivingLicense, ZH_WORDS_GETTER("driver.field.driving-license"));
	API_DTO_FIELD_DEFAULT(String, shorthandCode, ZH_WORDS_GETTER("driver.field.shorthand-code"));
	API_DTO_FIELD_DEFAULT(Int32, businessMode, ZH_WORDS_GETTER("driver.field.business-mode"));
	API_DTO_FIELD_DEFAULT(Int32, vehicleClass, ZH_WORDS_GETTER("driver.field.vehicle-class"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("driver.field.audit-status"));
	API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("driver.field.status"));
	API_DTO_FIELD_DEFAULT(String, managerName, ZH_WORDS_GETTER("driver.field.manager-name"));
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("driver.field.create-user-name"));
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("driver.field.create-time"));
};

/**
 * Driver detail object, extends base info with bank list and vehicle relation.
 */
class DriverDetailDTO : public DriverBaseDTO
{
	DTO_INIT(DriverDetailDTO, DriverBaseDTO);
	DTO_FIELD(List<DriverVehicleDTO::Wrapper>, driverVehicleList);

	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("driver.field.driver-id"));
	API_DTO_FIELD_DEFAULT(String, enterpriseName, ZH_WORDS_GETTER("driver.field.enterprise-name"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("driver.field.audit-status"));
	API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("driver.field.status"));
	API_DTO_FIELD_DEFAULT(String, managerName, ZH_WORDS_GETTER("driver.field.manager-name"));
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("driver.field.create-user-name"));
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("driver.field.create-time"));
	API_DTO_FIELD_DEFAULT(List<DriverBankDTO::Wrapper>, bankList, ZH_WORDS_GETTER("driver.add.field.bank-list"));
	API_DTO_FIELD_DEFAULT(DriverTaxRegisterDTO::Wrapper, taxRegister, ZH_WORDS_GETTER("driver.add.field.tax-register"));
};

/**
 * Driver modify data transfer object.
 */
class DriverDTO : public oatpp::DTO
{
	DTO_INIT(DriverDTO, DTO);

	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("driver.field.driver-id"));
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("driver.field.driver-name"));
	API_DTO_FIELD_DEFAULT(String, telephone, ZH_WORDS_GETTER("driver.field.telephone"));
	API_DTO_FIELD_DEFAULT(Int32, businessMode, ZH_WORDS_GETTER("driver.field.business-mode"));
	API_DTO_FIELD_DEFAULT(String, shorthandCode, ZH_WORDS_GETTER("driver.field.shorthand-code"));
	API_DTO_FIELD_DEFAULT(String, vehicleClass, ZH_WORDS_GETTER("driver.field.vehicle-class"));

public:
	std::string validate()
	{
		auto isBlank = [](const oatpp::String& text) {
			return !text || text->find_first_not_of(" \t\r\n") == std::string::npos;
			};

		if(!driverId || driverId <= 0)
			return ZH_WORDS_GETTER("driver.error.driver-id");

		if(isBlank(driverName))
			return ZH_WORDS_GETTER("driver.error.driver-name");

		if(isBlank(telephone))
			return ZH_WORDS_GETTER("driver.error.telephone");

		if(!businessMode || businessMode < 1 || businessMode > 3)
			return ZH_WORDS_GETTER("driver.error.business-mode");

		if(isBlank(shorthandCode))
			return ZH_WORDS_GETTER("driver.error.shorthand-code");

		if(shorthandCode->size() > 100)
			return ZH_WORDS_GETTER("driver.error.shorthand-length");

		return "";
	}
};

/**
 * Driver audit dedicated object.
 */
class DriverAuditDTO : public oatpp::DTO
{
	DTO_INIT(DriverAuditDTO, DTO);

	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("driver.field.driver-id"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("driver.field.audit-status"));
	API_DTO_FIELD_DEFAULT(String, auditRemark, ZH_WORDS_GETTER("driver.field.audit-remark"));

public:
	std::string validate()
	{
		auto isBlank = [](const oatpp::String& text) {
			return !text || text->find_first_not_of(" \t\r\n") == std::string::npos;
			};

		if(!driverId || driverId <= 0)
			return ZH_WORDS_GETTER("driver.error.driver-id");

		if(!auditStatus || (*auditStatus != 2 && *auditStatus != 3))
			return ZH_WORDS_GETTER("driver.error.audit-status");

		if(*auditStatus == 3 && isBlank(auditRemark))
			return ZH_WORDS_GETTER("driver.error.audit-remark");

		return "";
	}
};

/**
 * Driver page data transfer object.
 */
class DriverPageDTO : public PageDTO<DriverListDTO::Wrapper>
{
	DTO_INIT(DriverPageDTO, PageDTO<DriverListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_DTO_
