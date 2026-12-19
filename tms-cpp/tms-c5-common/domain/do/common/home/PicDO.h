#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yiqi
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
#ifndef _PIC_DO_H_
#define _PIC_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Pic data object, mapped to table t_pic.
 */
class PicDO : public BaseDO
{
	// Primary key, Pic id
	MYSQL_SYNTHESIZE(int64_t, picId, PicId);
	// Type
	MYSQL_SYNTHESIZE(int, type, Type);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Title
	MYSQL_SYNTHESIZE(string, title, Title);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Img key
	MYSQL_SYNTHESIZE(string, imgKey, ImgKey);
	// Enable flag
	MYSQL_SYNTHESIZE(int, enableFlag, EnableFlag);
	// Seq
	MYSQL_SYNTHESIZE(uint32_t, seq, Seq);
	// Start time
	MYSQL_SYNTHESIZE(string, startTime, StartTime);
	// End time
	MYSQL_SYNTHESIZE(string, endTime, EndTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
public:
	PicDO() : BaseDO("t_pic")
	{
		MYSQL_ADD_FIELD_PK("pic_id", "ll", picId);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("title", "s", title);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("img_key", "s", imgKey);
		MYSQL_ADD_FIELD("enable_flag", "i", enableFlag);
		MYSQL_ADD_FIELD("seq", "ui", seq);
		MYSQL_ADD_FIELD("start_time", "dt", startTime);
		MYSQL_ADD_FIELD("end_time", "dt", endTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
	}
};

typedef std::shared_ptr<PicDO> PtrPicDO;

#endif // !_PIC_DO_H_
