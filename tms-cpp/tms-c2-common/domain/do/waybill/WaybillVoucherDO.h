#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#ifndef _WAYBILL_VOUCHER_DO_H_
#define _WAYBILL_VOUCHER_DO_H_

#include "../DoInclude.h"
#include <optional>

/**
 * Load / unload voucher data object, maps to table t_waybill_voucher.
 * One waybill has at most one voucher of each type, see unique key (waybill_id, type).
 */
class WaybillVoucherDO : public BaseDO
{
	// Voucher ID
	MYSQL_SYNTHESIZE(uint64_t, waybillVoucherId, WaybillVoucherId);
	// Waybill ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Voucher type, 1 load, 2 unload
	MYSQL_SYNTHESIZE(int, type, Type);
	// Voucher attachment
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// Scene attachment, photo of the driver and the vehicle
	MYSQL_SYNTHESIZE(string, sceneAttachment, SceneAttachment);
	// Pound list attachment
	MYSQL_SYNTHESIZE(string, poundListAttachment, PoundListAttachment);
	// Location text
	MYSQL_SYNTHESIZE(string, location, Location);
	// Longitude
	MYSQL_SYNTHESIZE(string, longitude, Longitude);
	// Latitude
	MYSQL_SYNTHESIZE(string, latitude, Latitude);
	// Area code
	MYSQL_SYNTHESIZE(string, adcode, Adcode);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Creator user type
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// Creator user type description
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Upload time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	// Read from the parent waybill, not a voucher column.
	std::optional<double> poundWeight;

	WaybillVoucherDO() : BaseDO("t_waybill_voucher")
	{
		MYSQL_ADD_FIELD_PK("waybill_voucher_id", "ull", waybillVoucherId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, true);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD_NULLABLE("scene_attachment", "s", sceneAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("pound_list_attachment", "s", poundListAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("location", "s", location, true);
		MYSQL_ADD_FIELD_NULLABLE("longitude", "s", longitude, true);
		MYSQL_ADD_FIELD_NULLABLE("latitude", "s", latitude, true);
		MYSQL_ADD_FIELD_NULLABLE("adcode", "s", adcode, true);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, true);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<WaybillVoucherDO> PtrWaybillVoucherDO;

#endif // !_WAYBILL_VOUCHER_DO_H_
