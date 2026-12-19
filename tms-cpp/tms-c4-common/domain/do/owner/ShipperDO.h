#pragma once

/*
 Copyright Zero One Star. All rights reserved.
 @Author: c4 team
 @Date: 2026/11/25
*/
#ifndef _SHIPPER_DO_H_
#define _SHIPPER_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Shipper table domain object.
 */
class ShipperDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int, shipperNature, ShipperNature);
    MYSQL_SYNTHESIZE(string, consignor, Consignor);
    MYSQL_SYNTHESIZE(string, shortName, ShortName);
    MYSQL_SYNTHESIZE(string, shipperPhone, ShipperPhone);
    MYSQL_SYNTHESIZE(string, accessKey, AccessKey);
    MYSQL_SYNTHESIZE(int, tagType, TagType);
    MYSQL_SYNTHESIZE(int, grade, Grade);
    MYSQL_SYNTHESIZE(string, fax, Fax);
    MYSQL_SYNTHESIZE(string, consignorId, ConsignorId);
    MYSQL_SYNTHESIZE(string, consignorImage, ConsignorImage);
    MYSQL_SYNTHESIZE(string, legalPersonName, LegalPersonName);
    MYSQL_SYNTHESIZE(string, legalPersonIdNumber, LegalPersonIdNumber);
    MYSQL_SYNTHESIZE(string, legalPersonPhone, LegalPersonPhone);
    MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(uint64_t, customerServiceId, CustomerServiceId);
    MYSQL_SYNTHESIZE(string, area, Area);
    MYSQL_SYNTHESIZE(int, makeInvoiceFlag, MakeInvoiceFlag);
    MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(int, deductTaxFlag, DeductTaxFlag);
    MYSQL_SYNTHESIZE(double, deductTaxRatio, DeductTaxRatio);
    MYSQL_SYNTHESIZE(int, accountPeriod, AccountPeriod);
    MYSQL_SYNTHESIZE(string, address, Address);
    MYSQL_SYNTHESIZE(string, remark, Remark);
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    MYSQL_SYNTHESIZE(int, verifyFlag, VerifyFlag);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(string, mnemonicCode, MnemonicCode);
    MYSQL_SYNTHESIZE(int, disableFlag, DisableFlag);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    ShipperDO() : BaseDO("t_shipper")
    {
        MYSQL_ADD_FIELD_PK("shipper_id", "ull", shipperId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("shipper_nature", "i", shipperNature);
        MYSQL_ADD_FIELD("consignor", "s", consignor);
        MYSQL_ADD_FIELD("short_name", "s", shortName);
        MYSQL_ADD_FIELD_NULLABLE("shipper_phone", "s", shipperPhone, true);
        MYSQL_ADD_FIELD_NULLABLE("access_key", "s", accessKey, true);
        MYSQL_ADD_FIELD_NULLABLE("tag_type", "i", tagType, true);
        MYSQL_ADD_FIELD_NULLABLE("grade", "i", grade, true);
        MYSQL_ADD_FIELD_NULLABLE("fax", "s", fax, true);
        MYSQL_ADD_FIELD_NULLABLE("consignor_id", "s", consignorId, true);
        MYSQL_ADD_FIELD_NULLABLE("consignor_image", "s", consignorImage, true);
        MYSQL_ADD_FIELD_NULLABLE("legal_person_name", "s", legalPersonName, true);
        MYSQL_ADD_FIELD_NULLABLE("legal_person_id_number", "s", legalPersonIdNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("legal_person_phone", "s", legalPersonPhone, true);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
        MYSQL_ADD_FIELD_NULLABLE("customer_service_id", "ull", customerServiceId, true);
        MYSQL_ADD_FIELD_NULLABLE("area", "s", area, true);
        MYSQL_ADD_FIELD("make_invoice_flag", "i", makeInvoiceFlag);
        MYSQL_ADD_FIELD("tax_point", "d", taxPoint);
        MYSQL_ADD_FIELD("deduct_tax_flag", "i", deductTaxFlag);
        MYSQL_ADD_FIELD("deduct_tax_ratio", "d", deductTaxRatio);
        MYSQL_ADD_FIELD("account_period", "i", accountPeriod);
        MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD_NULLABLE("verify_flag", "i", verifyFlag, true);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
        MYSQL_ADD_FIELD_NULLABLE("mnemonic_code", "s", mnemonicCode, true);
        MYSQL_ADD_FIELD("disable_flag", "i", disableFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<ShipperDO> PtrShipperDO;

#endif // _SHIPPER_DO_H_
