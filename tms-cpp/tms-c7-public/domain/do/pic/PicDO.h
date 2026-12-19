#pragma once

#include "../DoInclude.h"

// 对应数据库表 t_pic
// 承载图片投放信息、有效期和企业隔离字段
class PicDO : public BaseDO
{
    // 图片主键
    MYSQL_SYNTHESIZE(int64_t, picId, PicId);

    // 图片投放类型
    MYSQL_SYNTHESIZE(int, type, Type);

    // 图片所属企业 ID
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);

    // 图片标题
    MYSQL_SYNTHESIZE(std::string, title, Title);

    // 图片备注
    MYSQL_SYNTHESIZE(std::string, remark, Remark);

    // 图片相对存储键
    MYSQL_SYNTHESIZE(std::string, imgKey, ImgKey);

    // 图片启用状态
    MYSQL_SYNTHESIZE(uint32_t, enableFlag, EnableFlag);

    // 图片排序值
    MYSQL_SYNTHESIZE(uint32_t, seq, Seq);

    // 图片有效期开始时间
    MYSQL_SYNTHESIZE(std::string, startTime, StartTime);

    // 图片有效期结束时间
    MYSQL_SYNTHESIZE(std::string, endTime, EndTime);

    // 图片记录更新时间
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

    // 图片记录创建时间
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

    // 图片创建人 ID
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);

    // 图片创建人名称
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);

public:
    PicDO() : BaseDO("t_pic")
    {
        // 图片主键
        MYSQL_ADD_FIELD_PK("pic_id", "ll", picId);

        // 图片类型和企业隔离字段
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);

        // 图片描述信息
        MYSQL_ADD_FIELD("title", "s", title);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("img_key", "s", imgKey);

        // 启用状态和排序
        MYSQL_ADD_FIELD("enable_flag", "ui", enableFlag);
        MYSQL_ADD_FIELD("seq", "ui", seq);

        // 图片有效期
        MYSQL_ADD_FIELD("start_time", "dt", startTime);
        MYSQL_ADD_FIELD("end_time", "dt", endTime);

        // 审计时间
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);

        // 创建人信息
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD_NULLABLE(
            "create_user_name",
            "s",
            createUserName,
            true);
    }
};

typedef std::shared_ptr<PicDO> PtrPicDO;
