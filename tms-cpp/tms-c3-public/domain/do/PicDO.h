#pragma once
#ifndef _PICDO_H_
#define _PICDO_H_

#include "DoInclude.h"
#include <cstdint>

// Picture management data model
class PicDO : public BaseDO {

	// Picture ID
	MYSQL_SYNTHESIZE(uint64_t, picId, PicId);
	// Delivery type
	MYSQL_SYNTHESIZE(int32_t, type, Type);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Picture title
	MYSQL_SYNTHESIZE(std::string, title, Title);
	// Remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// Picture key
	MYSQL_SYNTHESIZE(std::string, imgKey, ImgKey);
	// Enable flag
	MYSQL_SYNTHESIZE(int, enableFlag, EnableFlag);
	// Display sequence
	MYSQL_SYNTHESIZE(uint32_t, seq, Seq);
	// Effective start time
	MYSQL_SYNTHESIZE(std::string, startTime, StartTime);
	// Effective end time
	MYSQL_SYNTHESIZE(std::string, endTime, EndTime);
	// Update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// Creation time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	// Creator ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator name
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);

public:
	PicDO() : BaseDO("t_pic") {

		MYSQL_ADD_FIELD_PK("pic_id", "ull", picId);
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("title", "s", title, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("img_key", "s", imgKey, false);
		MYSQL_ADD_FIELD_NULLABLE("enable_flag", "i", enableFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("seq", "ui", seq, false);
		MYSQL_ADD_FIELD_NULLABLE("start_time", "dt", startTime, false);
		MYSQL_ADD_FIELD_NULLABLE("end_time", "dt", endTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
	}
};

// Smart pointer alias
typedef std::shared_ptr<PicDO> PtrPicDO;

#endif // !_PICDO_H_