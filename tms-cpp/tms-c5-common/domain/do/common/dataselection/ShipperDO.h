#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
 @Date: 2026/11/25 16:38:39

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
#ifndef _SHIPPER_DO_H_
#define _SHIPPER_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Shipper data object, mapped to table t_shipper.
 */
class ShipperDO : public BaseDO
{
	// Primary key, Shipper id
	MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Shipper nature
	MYSQL_SYNTHESIZE(int, shipperNature, ShipperNature);
	// Consignor
	MYSQL_SYNTHESIZE(string, consignor, Consignor);
	// Short name
	MYSQL_SYNTHESIZE(string, shortName, ShortName);
	// Shipper phone
	MYSQL_SYNTHESIZE(string, shipperPhone, ShipperPhone);
	// Access key
	MYSQL_SYNTHESIZE(string, accessKey, AccessKey);
	// Tag type
	MYSQL_SYNTHESIZE(int, tagType, TagType);
	// Grade
	MYSQL_SYNTHESIZE(int, grade, Grade);
	// Fax
	MYSQL_SYNTHESIZE(string, fax, Fax);
	// Consignor id
	MYSQL_SYNTHESIZE(string, consignorId, ConsignorId);
	// Consignor image
	MYSQL_SYNTHESIZE(string, consignorImage, ConsignorImage);
	// Legal person name
	MYSQL_SYNTHESIZE(string, legalPersonName, LegalPersonName);
	// Legal person id number
	MYSQL_SYNTHESIZE(string, legalPersonIdNumber, LegalPersonIdNumber);
	// Legal person phone
	MYSQL_SYNTHESIZE(string, legalPersonPhone, LegalPersonPhone);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Customer service id
	MYSQL_SYNTHESIZE(int64_t, customerServiceId, CustomerServiceId);
	// Area
	MYSQL_SYNTHESIZE(string, area, Area);
	// Make invoice flag
	MYSQL_SYNTHESIZE(int, makeInvoiceFlag, MakeInvoiceFlag);
	// Tax point
	MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
	// Deduct tax flag
	MYSQL_SYNTHESIZE(int, deductTaxFlag, DeductTaxFlag);
	// Deduct tax ratio
	MYSQL_SYNTHESIZE(double, deductTaxRatio, DeductTaxRatio);
	// Account period
	MYSQL_SYNTHESIZE(int, accountPeriod, AccountPeriod);
	// Address
	MYSQL_SYNTHESIZE(string, address, Address);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Attachment
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// Verify flag
	MYSQL_SYNTHESIZE(int, verifyFlag, VerifyFlag);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Audit remark
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// Mnemonic code
	MYSQL_SYNTHESIZE(string, mnemonicCode, MnemonicCode);
	// Disable flag
	MYSQL_SYNTHESIZE(int, disableFlag, DisableFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	ShipperDO() : BaseDO("t_shipper")
	{
		MYSQL_ADD_FIELD_PK("shipper_id", "ll", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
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
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
		MYSQL_ADD_FIELD_NULLABLE("customer_service_id", "ll", customerServiceId, true);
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
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<ShipperDO> PtrShipperDO;

#endif // !_SHIPPER_DO_H_
