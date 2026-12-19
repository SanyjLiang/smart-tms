#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/26 10:00:00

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
#ifndef _PIC_DO_
#define _PIC_DO_
#include "../DoInclude.h"

/**
 * Pic data object, maps to table t_pic.
 */
class t_picDO : public BaseDO
{
    // pic id
    MYSQL_SYNTHESIZE(string, picId, PicId);
    // launch type
    MYSQL_SYNTHESIZE(int, type, Type);
    // enterprise id
    MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
    // pic title
    MYSQL_SYNTHESIZE(string, title, Title);
    // remark
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // image key
    MYSQL_SYNTHESIZE(string, imgKey, ImgKey);
    // enable flag
    MYSQL_SYNTHESIZE(int, enableFlag, EnableFlag);
    // sort sequence
    MYSQL_SYNTHESIZE(int, seq, Seq);
    // valid start time
    MYSQL_SYNTHESIZE(string, startTime, StartTime);
    // valid end time
    MYSQL_SYNTHESIZE(string, endTime, EndTime);
    // update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // create user id
    MYSQL_SYNTHESIZE(string, createUserId, CreateUserId);
    // create user name
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
public:
    t_picDO() : BaseDO("t_pic")
    {
        MYSQL_ADD_FIELD_PK("pic_id", "s", picId);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
        MYSQL_ADD_FIELD("title", "s", title);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("img_key", "s", imgKey);
        MYSQL_ADD_FIELD("enable_flag", "i", enableFlag);
        MYSQL_ADD_FIELD("seq", "i", seq);
        MYSQL_ADD_FIELD("start_time", "s", startTime);
        MYSQL_ADD_FIELD("end_time", "s", endTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("create_user_id", "s", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
    }
};

typedef std::shared_ptr<t_picDO> PtrPicDO;
#endif // !_PIC_DO_