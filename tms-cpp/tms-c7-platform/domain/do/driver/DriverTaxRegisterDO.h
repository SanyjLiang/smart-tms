#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/25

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
#ifndef _DRIVER_TAX_REGISTER_DO_H_
#define _DRIVER_TAX_REGISTER_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Database entity for table t_driver_tax_register.
 * Stores the tax registration info of a driver.
 */
class DriverTaxRegisterDO : public BaseDO
{
	// Primary key, shared with the driver bank id.
	MYSQL_SYNTHESIZE(int64_t, bankId, BankId);
	// Driver id, links to t_driver.driver_id.
	MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
	// Taxpayer name.
	MYSQL_SYNTHESIZE(string, name, Name);
	// Taxpayer id card number.
	MYSQL_SYNTHESIZE(string, idCard, IdCard);
	// Taxpayer phone number.
	MYSQL_SYNTHESIZE(string, phone, Phone);
	// Taxpayer address.
	MYSQL_SYNTHESIZE(string, address, Address);
	// Attachment of the front side of the taxpayer id card.
	MYSQL_SYNTHESIZE(string, idCardFrontAttachment, IdCardFrontAttachment);
	// Update time.
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time.
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DriverTaxRegisterDO() : BaseDO("t_driver_tax_register")
	{
		MYSQL_ADD_FIELD_PK("bank_id", "ll", bankId);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("name", "s", name, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card", "s", idCard, true);
		MYSQL_ADD_FIELD_NULLABLE("phone", "s", phone, true);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card_front_attachment", "s", idCardFrontAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, false);
	}
};

// Smart pointer alias for DriverTaxRegisterDO.
typedef std::shared_ptr<DriverTaxRegisterDO> PtrDriverTaxRegisterDO;

#endif // !_DRIVER_TAX_REGISTER_DO_H_
