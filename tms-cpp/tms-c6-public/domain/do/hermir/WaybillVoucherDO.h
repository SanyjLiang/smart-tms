#pragma once

#include <cstdint>
#include "../DoInclude.h"

class WaybillVoucherDO : public BaseDO
{
	MYSQL_SYNTHESIZE(std::int64_t, waybillVoucherId, WaybillVoucherId);
	MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
	MYSQL_SYNTHESIZE(int, type, Type);
	MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
	MYSQL_SYNTHESIZE(std::string, sceneAttachment, SceneAttachment);
	MYSQL_SYNTHESIZE(std::string, poundListAttachment, PoundListAttachment);
	MYSQL_SYNTHESIZE(std::string, location, Location);
	MYSQL_SYNTHESIZE(std::string, longitude, Longitude);
	MYSQL_SYNTHESIZE(std::string, latitude, Latitude);
	MYSQL_SYNTHESIZE(std::string, adcode, Adcode);
	MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	WaybillVoucherDO() : BaseDO("t_waybill_voucher")
	{
		MYSQL_ADD_FIELD_PK("waybill_voucher_id", "ll", waybillVoucherId);
		MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("attachment", "s", attachment);
		MYSQL_ADD_FIELD("scene_attachment", "s", sceneAttachment);
		MYSQL_ADD_FIELD("pound_list_attachment", "s", poundListAttachment);
		MYSQL_ADD_FIELD("location", "s", location);
		MYSQL_ADD_FIELD("longitude", "s", longitude);
		MYSQL_ADD_FIELD("latitude", "s", latitude);
		MYSQL_ADD_FIELD("adcode", "s", adcode);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

using PtrWaybillVoucherDO = std::shared_ptr<WaybillVoucherDO>;
