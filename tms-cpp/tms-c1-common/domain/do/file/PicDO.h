#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: azhe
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
#ifndef _PICDO_H_
#define _PICDO_H_

#include "../DoInclude.h"
#include <cstdint>

// 对应数据表 t_pic（图片管理）
class PicDO : public BaseDO {
    // 主键id
    MYSQL_SYNTHESIZE(int64_t, picId, PicId);
    // 投放类型
    MYSQL_SYNTHESIZE(int, type, Type);
    // 企业id
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // 图片标题
    MYSQL_SYNTHESIZE(string, title, Title);
    // 备注
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // 图片链接key
    MYSQL_SYNTHESIZE(string, imgKey, ImgKey);
    // 是否启用
    MYSQL_SYNTHESIZE(int, enableFlag, EnableFlag);
    // 排序
    MYSQL_SYNTHESIZE(int, seq, Seq);
    // 开始有效时间
    MYSQL_SYNTHESIZE(string, startTime, StartTime);
    // 结束有效时间
    MYSQL_SYNTHESIZE(string, endTime, EndTime);
    // 修改时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 添加时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 创建人
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // 创建人姓名
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
public:
    PicDO() : BaseDO("t_pic") {
        MYSQL_ADD_FIELD_PK("pic_id", "ll", picId);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
        MYSQL_ADD_FIELD("title", "s", title);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("img_key", "s", imgKey);
        MYSQL_ADD_FIELD("enable_flag", "i", enableFlag);
        MYSQL_ADD_FIELD("seq", "i", seq);
        MYSQL_ADD_FIELD("start_time", "dt", startTime);
        MYSQL_ADD_FIELD("end_time", "dt", endTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
    }
};

typedef std::shared_ptr<PicDO> PtrPicDO;

#endif // !_PICDO_H_
