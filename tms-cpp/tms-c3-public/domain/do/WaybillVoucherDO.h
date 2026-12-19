#pragma once
#ifndef WAYBILLVOUCHERDO_H
#define WAYBILLVOUCHERDO_H

#include "DoInclude.h"
#include <cstdint>

// 运单凭证信息数据模型
class WaybillVoucherDO : public BaseDO {

	// 凭证唯一标识
	MYSQL_SYNTHESIZE(uint64_t, waybillVoucherId, WaybillVoucherId);
	// 运单唯一标识
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 凭证类型（1装货 2卸货 101装箱 102卸箱）
	MYSQL_SYNTHESIZE(int32_t, type, Type);
	// 凭证附件
	MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
	// 人车合影
	MYSQL_SYNTHESIZE(std::string, sceneAttachment, SceneAttachment);
	// 称重票据附件
	MYSQL_SYNTHESIZE(std::string, poundListAttachment, PoundListAttachment);
	// Location
	MYSQL_SYNTHESIZE(std::string, location, Location);
	// Longitude
	MYSQL_SYNTHESIZE(std::string, longitude, Longitude);
	// Latitude
	MYSQL_SYNTHESIZE(std::string, latitude, Latitude);
	// Area code
	MYSQL_SYNTHESIZE(std::string, adcode, Adcode);
	// Creator ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator name
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// Creator type
	MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
	// Creator type description
	MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
	// Creation time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	WaybillVoucherDO() : BaseDO("t_waybill_voucher") {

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
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, true);
	}
};

typedef std::shared_ptr<WaybillVoucherDO> PtrWaybillVoucherDO;

#endif // !WAYBILLVOUCHERDO_H