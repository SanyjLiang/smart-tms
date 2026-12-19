#pragma once
#ifndef _PIC_DO_
#define _PIC_DO_

#include "../DoInclude.h"
#include <cstdint>

class PicDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, picId, PicId);
    MYSQL_SYNTHESIZE(int, type, Type);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::string, title, Title);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, imgKey, ImgKey);
    MYSQL_SYNTHESIZE(std::uint32_t, enableFlag, EnableFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, seq, Seq);
    MYSQL_SYNTHESIZE(std::string, startTime, StartTime);
    MYSQL_SYNTHESIZE(std::string, endTime, EndTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);

public:
    PicDO() : BaseDO("t_pic")
    {
        MYSQL_ADD_FIELD_PK("pic_id", "ll", picId);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
        MYSQL_ADD_FIELD("title", "s", title);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("img_key", "s", imgKey);
        MYSQL_ADD_FIELD("enable_flag", "ui", enableFlag);
        MYSQL_ADD_FIELD("seq", "ui", seq);
        MYSQL_ADD_FIELD("start_time", "dt", startTime);
        MYSQL_ADD_FIELD("end_time", "dt", endTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
    }

    PicDO(PicDO&&) = delete;
    PicDO& operator=(PicDO&&) = delete;
};

using PtrPicDO = std::shared_ptr<PicDO>;

#endif
