#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 21:20:00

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
#ifndef _SHIPPER_DO_
#define _SHIPPER_DO_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Shipper database entity mapped to table t_shipper.
 */
class ShipperDO : public BaseDO
{
	// Shipper ID
	MYSQL_SYNTHESIZE(std::uint64_t, shipperId, ShipperId);
	// Enterprise ID
	MYSQL_SYNTHESIZE(std::uint64_t, enterpriseId, EnterpriseId);
	// Shipper nature (0: enterprise, 1: individual)
	MYSQL_SYNTHESIZE(std::int32_t, shipperNature, ShipperNature);
	// Shipper full name
	MYSQL_SYNTHESIZE(std::string, consignor, Consignor);
	// Shipper short name
	MYSQL_SYNTHESIZE(std::string, shortName, ShortName);
	// Shipper contact phone
	MYSQL_SYNTHESIZE(std::string, shipperPhone, ShipperPhone);
	// Access key
	MYSQL_SYNTHESIZE(std::string, accessKey, AccessKey);
	// Tag type
	MYSQL_SYNTHESIZE(std::int32_t, tagType, TagType);
	// Shipper grade
	MYSQL_SYNTHESIZE(std::int32_t, grade, Grade);
	// Fax number
	MYSQL_SYNTHESIZE(std::string, fax, Fax);
	// Unified social credit code
	MYSQL_SYNTHESIZE(std::string, consignorId, ConsignorId);
	// Unified social credit code image URL or key
	MYSQL_SYNTHESIZE(std::string, consignorImage, ConsignorImage);
	// Legal representative name
	MYSQL_SYNTHESIZE(std::string, legalPersonName, LegalPersonName);
	// Legal representative ID number
	MYSQL_SYNTHESIZE(std::string, legalPersonIdNumber, LegalPersonIdNumber);
	// Legal representative phone
	MYSQL_SYNTHESIZE(std::string, legalPersonPhone, LegalPersonPhone);
	// Manager employee ID
	MYSQL_SYNTHESIZE(std::uint64_t, managerId, ManagerId);
	// Customer service employee ID
	MYSQL_SYNTHESIZE(std::uint64_t, customerServiceId, CustomerServiceId);
	// Region location
	MYSQL_SYNTHESIZE(std::string, area, Area);
	// Invoice requirement flag (0: no, 1: yes)
	MYSQL_SYNTHESIZE(std::uint32_t, makeInvoiceFlag, MakeInvoiceFlag);
	// Tax point
	MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
	// Tax deduction flag (0: no, 1: yes)
	MYSQL_SYNTHESIZE(std::uint32_t, deductTaxFlag, DeductTaxFlag);
	// Tax deduction ratio
	MYSQL_SYNTHESIZE(double, deductTaxRatio, DeductTaxRatio);
	// Account settlement period in days
	MYSQL_SYNTHESIZE(std::int32_t, accountPeriod, AccountPeriod);
	// Detailed address
	MYSQL_SYNTHESIZE(std::string, address, Address);
	// Remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// Attachment
	MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
	// Verification status flag
	MYSQL_SYNTHESIZE(std::int32_t, verifyFlag, VerifyFlag);
	// Audit status
	MYSQL_SYNTHESIZE(std::int32_t, auditStatus, AuditStatus);
	// Audit remark
	MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
	// Mnemonic code
	MYSQL_SYNTHESIZE(std::string, mnemonicCode, MnemonicCode);
	// Disabled status flag (0: enabled, 1: disabled)
	MYSQL_SYNTHESIZE(std::int32_t, disableFlag, DisableFlag);
	// Deleted status flag (0: active, 1: deleted)
	MYSQL_SYNTHESIZE(std::uint32_t, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(std::uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// Creation time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	// Last update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
	ShipperDO() : BaseDO("t_shipper")
	{
		MYSQL_ADD_FIELD_PK("shipper_id", "ull", shipperId);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("shipper_nature", "i", shipperNature, false);
		MYSQL_ADD_FIELD_NULLABLE("consignor", "s", consignor, false);
		MYSQL_ADD_FIELD_NULLABLE("short_name", "s", shortName, false);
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
		MYSQL_ADD_FIELD_NULLABLE("make_invoice_flag", "ui", makeInvoiceFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("tax_point", "d", taxPoint, false);
		MYSQL_ADD_FIELD_NULLABLE("deduct_tax_flag", "ui", deductTaxFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("deduct_tax_ratio", "d", deductTaxRatio, false);
		MYSQL_ADD_FIELD_NULLABLE("account_period", "i", accountPeriod, false);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD_NULLABLE("verify_flag", "i", verifyFlag, true);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD_NULLABLE("mnemonic_code", "s", mnemonicCode, true);
		MYSQL_ADD_FIELD_NULLABLE("disable_flag", "i", disableFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "ui", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

// Smart pointer alias for ShipperDO
typedef std::shared_ptr<ShipperDO> PtrShipperDO;

#endif // !_SHIPPER_DO_
