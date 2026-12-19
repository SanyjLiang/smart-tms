#pragma once
#ifndef _WAYBILLVOUCHERLOADDO_
#define _WAYBILLVOUCHERLOADDO_

#include "../DoInclude.h"
#include <cstdint>

class WaybillVoucherDO : public BaseDO {
public:
	MYSQL_SYNTHESIZE(int, waybill_id, WaybillId);
	MYSQL_SYNTHESIZE(int, type, Type);
	MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
	MYSQL_SYNTHESIZE(std::string, scene_attachment, SceneAttachment);
	MYSQL_SYNTHESIZE(std::string, pound_list_attachment, PoundListAttachment);
	MYSQL_SYNTHESIZE(std::string, location, Location);
	MYSQL_SYNTHESIZE(double, longitude, Longitude);
	MYSQL_SYNTHESIZE(double, latitude, Latitude);
	MYSQL_SYNTHESIZE(std::string, create_time, CreateTime);

public:
	WaybillVoucherDO() : BaseDO("t_waybill_voucher")
	{
		// 主键改成 waybill_id，int类型
		MYSQL_ADD_FIELD_PK("waybill_id", "d", waybill_id);
		MYSQL_ADD_FIELD("type", "t", type);
		MYSQL_ADD_FIELD("attachment", "s", attachment);
		MYSQL_ADD_FIELD("scene_attachment", "s", scene_attachment);
		MYSQL_ADD_FIELD("pound_list_attachment", "s", pound_list_attachment);
		MYSQL_ADD_FIELD("location", "s", location);
		MYSQL_ADD_FIELD("longitude", "d", longitude);
		MYSQL_ADD_FIELD("latitude", "d", latitude);
		MYSQL_ADD_FIELD("create_time", "s", create_time);
	}
};

typedef std::shared_ptr<WaybillVoucherDO> PtrWaybillVoucherDO;

#endif // _WAYBILL_VOUCHER_DO_
