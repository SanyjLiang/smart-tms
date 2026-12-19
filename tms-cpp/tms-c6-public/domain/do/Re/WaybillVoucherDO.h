#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/12/04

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
#ifndef _WAYBILL_VOUCHER_DO_
#define _WAYBILL_VOUCHER_DO_
#include "../DoInclude.h"
#include <cstdint>

class WaybillVoucherDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, waybillVoucherId, WaybillVoucherId);
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	MYSQL_SYNTHESIZE(int, type, Type);
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	MYSQL_SYNTHESIZE(string, sceneAttachment, SceneAttachment);
	MYSQL_SYNTHESIZE(string, poundListAttachment, PoundListAttachment);
	MYSQL_SYNTHESIZE(string, location, Location);
	MYSQL_SYNTHESIZE(double, longitude, Longitude);
	MYSQL_SYNTHESIZE(double, latitude, Latitude);
	MYSQL_SYNTHESIZE(string, adcode, Adcode);
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	WaybillVoucherDO() : BaseDO("t_waybill_voucher")
	{
		MYSQL_ADD_FIELD_PK("waybill_voucher_id", "ull", waybillVoucherId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, true);
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, true);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD_NULLABLE("scene_attachment", "s", sceneAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("pound_list_attachment", "s", poundListAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("location", "s", location, true);
		MYSQL_ADD_FIELD_NULLABLE("longitude", "d", longitude, true);
		MYSQL_ADD_FIELD_NULLABLE("latitude", "d", latitude, true);
		MYSQL_ADD_FIELD_NULLABLE("adcode", "s", adcode, true);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, true);
	}
};

typedef std::shared_ptr<WaybillVoucherDO> PtrWaybillVoucherDO;

#endif // !_WAYBILL_VOUCHER_DO_