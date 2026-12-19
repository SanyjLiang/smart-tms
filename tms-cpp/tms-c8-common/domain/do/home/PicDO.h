#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:30:00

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

#include "../DoInclude.h"
#include <cstdint>

/**
 * Picture data object, maps to table t_pic.
 * Used by the mobile home page carousel list.
 */
class PicDO : public BaseDO
{
	// Picture ID
	MYSQL_SYNTHESIZE(uint64_t, picId, PicId);
	// Picture type, the carousel list is filtered by it
	MYSQL_SYNTHESIZE(int32_t, type, Type);
	// Picture title
	MYSQL_SYNTHESIZE(string, title, Title);
	// File key of the picture
	MYSQL_SYNTHESIZE(string, imgKey, ImgKey);
	// Enabled flag, 0 disabled, 1 enabled
	MYSQL_SYNTHESIZE(int32_t, enableFlag, EnableFlag);
	// Display order
	MYSQL_SYNTHESIZE(int32_t, seq, Seq);
	// Effective start time
	MYSQL_SYNTHESIZE(string, startTime, StartTime);
	// Effective end time
	MYSQL_SYNTHESIZE(string, endTime, EndTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	PicDO() : BaseDO("t_pic")
	{
		MYSQL_ADD_FIELD_PK("pic_id", "ull", picId);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("title", "s", title);
		MYSQL_ADD_FIELD("img_key", "s", imgKey);
		MYSQL_ADD_FIELD("enable_flag", "i", enableFlag);
		MYSQL_ADD_FIELD("seq", "i", seq);
		MYSQL_ADD_FIELD("start_time", "dt", startTime);
		MYSQL_ADD_FIELD("end_time", "dt", endTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<PicDO> PtrPicDO;

#endif // !_PIC_DO_H_
