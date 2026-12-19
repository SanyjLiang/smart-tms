#pragma once


#ifndef _LMZ_SHIPPER_DO_SHIPPER_DO_
#define _LMZ_SHIPPER_DO_SHIPPER_DO_
#include "../DoInclude.h"

class ShipperDO : public BaseDO {
    MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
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
    MYSQL_SYNTHESIZE(string, legalPersonIdNumber, LegalPersonIdNumber);
    MYSQL_SYNTHESIZE(string, legalPersonPhone, LegalPersonPhone);
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(int64_t, customerServiceId, CustomerServiceId);
    MYSQL_SYNTHESIZE(string, area, Area);
    MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(int, deductTaxFlag, DeductTaxFlag);
    MYSQL_SYNTHESIZE(double, deductTaxRatio, DeductTaxRatio);
    MYSQL_SYNTHESIZE(string, address, Address);
    MYSQL_SYNTHESIZE(string, remark, Remark);
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    MYSQL_SYNTHESIZE(int, verifyFlag, VerifyFlag);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(string, mnemonicCode, MnemonicCode);
    MYSQL_SYNTHESIZE(int, disableFlag, DisableFlag);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    t_shipperDO() : BaseDO("t_shipper")
    {
        MYSQL_ADD_FIELD("shipper_id", "ll", shipperId);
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
        MYSQL_ADD_FIELD("legal_person_id_number", "s", legalPersonIdNumber);
        MYSQL_ADD_FIELD("legal_person_phone", "s", legalPersonPhone);
        MYSQL_ADD_FIELD("manager_id", "ll", managerId);
        MYSQL_ADD_FIELD("customer_service_id", "ll", customerServiceId);
        MYSQL_ADD_FIELD("area", "s", area);
        MYSQL_ADD_FIELD("tax_point", "???", taxPoint);
        MYSQL_ADD_FIELD("deduct_tax_flag", "i", deductTaxFlag);
        MYSQL_ADD_FIELD("deduct_tax_ratio", "???", deductTaxRatio);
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
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);

    }
};



typedef std::shared_ptr<ShipperDO> PtrShipperDO;
#endif // !_LMZ_SHIPPER_DO_SHIPPER_DO_