#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c1-platform order group
 @Date: 2026/11/24 18:05:00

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
#ifndef _SHIPPERDO_H_
#define _SHIPPERDO_H_

#include "../DoInclude.h"
#include <cstdint>

class ShipperDO : public BaseDO {
    // Primary key, shipper id
    MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
    // Enterprise id the shipper belongs to
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // Shipper nature, 0 enterprise / 1 individual
    MYSQL_SYNTHESIZE(int32_t, shipperNature, ShipperNature);
    // Full name of the shipper
    MYSQL_SYNTHESIZE(std::string, consignor, Consignor);
    // Short name of the shipper
    MYSQL_SYNTHESIZE(std::string, shortName, ShortName);
    // Phone number of the shipper
    MYSQL_SYNTHESIZE(std::string, shipperPhone, ShipperPhone);
    // Access key of the shipper
    MYSQL_SYNTHESIZE(std::string, accessKey, AccessKey);
    // Tag type
    MYSQL_SYNTHESIZE(int32_t, tagType, TagType);
    // Grade of the shipper
    MYSQL_SYNTHESIZE(int32_t, grade, Grade);
    // Fax number
    MYSQL_SYNTHESIZE(std::string, fax, Fax);
    // Unified social credit code
    MYSQL_SYNTHESIZE(std::string, consignorId, ConsignorId);
    // Image of the unified social credit code
    MYSQL_SYNTHESIZE(std::string, consignorImage, ConsignorImage);
    // Legal person name
    MYSQL_SYNTHESIZE(std::string, legalPersonName, LegalPersonName);
    // Legal person id number
    MYSQL_SYNTHESIZE(std::string, legalPersonIdNumber, LegalPersonIdNumber);
    // Legal person phone
    MYSQL_SYNTHESIZE(std::string, legalPersonPhone, LegalPersonPhone);
    // Manager id, references t_employee.employee_id
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    // Customer service id, references t_employee.employee_id
    MYSQL_SYNTHESIZE(int64_t, customerServiceId, CustomerServiceId);
    // Area the shipper is located in
    MYSQL_SYNTHESIZE(std::string, area, Area);
    // Make invoice flag, 0 no / 1 yes
    MYSQL_SYNTHESIZE(int32_t, makeInvoiceFlag, MakeInvoiceFlag);
    // Tax point
    MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
    // Deduct tax flag, 0 no / 1 yes
    MYSQL_SYNTHESIZE(int32_t, deductTaxFlag, DeductTaxFlag);
    // Deduct tax ratio, percent
    MYSQL_SYNTHESIZE(double, deductTaxRatio, DeductTaxRatio);
    // Account period, in days
    MYSQL_SYNTHESIZE(int32_t, accountPeriod, AccountPeriod);
    // Detailed address
    MYSQL_SYNTHESIZE(std::string, address, Address);
    // Remark
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Attachment, comma separated file ids
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    // Verify flag, 0 not verified / 1 verified
    MYSQL_SYNTHESIZE(int32_t, verifyFlag, VerifyFlag);
    // Audit status
    MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    // Mnemonic code used for quick search
    MYSQL_SYNTHESIZE(std::string, mnemonicCode, MnemonicCode);
    // Disable flag, 0 enabled / 1 disabled
    MYSQL_SYNTHESIZE(int32_t, disableFlag, DisableFlag);
    // Delete flag, 0 not deleted / 1 deleted
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    // Creator id
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // Creator name
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    // Create time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // Update time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    ShipperDO() : BaseDO("t_shipper") {
        MYSQL_ADD_FIELD_PK("shipper_id", "ll", shipperId);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
        MYSQL_ADD_FIELD("shipper_nature", "i", shipperNature);
        MYSQL_ADD_FIELD("consignor", "s", consignor);
        MYSQL_ADD_FIELD("short_name", "s", shortName);
        MYSQL_ADD_FIELD("shipper_phone", "s", shipperPhone);
        MYSQL_ADD_FIELD("access_key", "s", accessKey);
        MYSQL_ADD_FIELD("tag_type", "i", tagType);
        MYSQL_ADD_FIELD("grade", "i", grade);
        MYSQL_ADD_FIELD("fax", "s", fax);
        MYSQL_ADD_FIELD("consignor_id", "s", consignorId);
        MYSQL_ADD_FIELD("consignor_image", "s", consignorImage);
        MYSQL_ADD_FIELD("legal_person_name", "s", legalPersonName);
        MYSQL_ADD_FIELD("legal_person_id_number", "s", legalPersonIdNumber);
        MYSQL_ADD_FIELD("legal_person_phone", "s", legalPersonPhone);
        MYSQL_ADD_FIELD("manager_id", "ll", managerId);
        MYSQL_ADD_FIELD("customer_service_id", "ll", customerServiceId);
        MYSQL_ADD_FIELD("area", "s", area);
        MYSQL_ADD_FIELD("make_invoice_flag", "i", makeInvoiceFlag);
        MYSQL_ADD_FIELD("tax_point", "d", taxPoint);
        MYSQL_ADD_FIELD("deduct_tax_flag", "i", deductTaxFlag);
        MYSQL_ADD_FIELD("deduct_tax_ratio", "d", deductTaxRatio);
        MYSQL_ADD_FIELD("account_period", "i", accountPeriod);
        MYSQL_ADD_FIELD("address", "s", address);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("attachment", "s", attachment);
        MYSQL_ADD_FIELD("verify_flag", "i", verifyFlag);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("mnemonic_code", "s", mnemonicCode);
        MYSQL_ADD_FIELD("disable_flag", "i", disableFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<ShipperDO> PtrShipperDO;

#endif // !_SHIPPERDO_H_
