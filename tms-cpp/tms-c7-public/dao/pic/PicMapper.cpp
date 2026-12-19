#include "stdafx.h"
#include "PicMapper.h"

PtrPicDO PicMapper::mapper(ResultSet* resultSet) const
{
    auto data = std::make_shared<PicDO>();

    // 图片主键、投放类型和企业归属。
    data->setPicId(resultSet->getInt64("pic_id"));
    data->setType(resultSet->getInt("type"));
    data->setEnterpriseId(resultSet->getInt64("enterprise_id"));

    // 图片描述信息和物理存储键。
    data->setTitle(resultSet->getString("title").c_str());
    data->setRemark(
        resultSet->isNull("remark")
            ? ""
            : resultSet->getString("remark").c_str());
    data->setImgKey(resultSet->getString("img_key").c_str());

    // enable_flag 和 seq 都是 int unsigned。
    data->setEnableFlag(resultSet->getUInt("enable_flag"));
    data->setSeq(resultSet->getUInt("seq"));

    // t_pic 的时间字段在数据库中是 datetime，这里沿用项目的字符串映射方式。
    data->setStartTime(resultSet->getString("start_time").c_str());
    data->setEndTime(resultSet->getString("end_time").c_str());
    data->setUpdateTime(resultSet->getString("update_time").c_str());
    data->setCreateTime(resultSet->getString("create_time").c_str());

    // 创建人信息。
    data->setCreateUserId(resultSet->getInt64("create_user_id"));
    data->setCreateUserName(
        resultSet->isNull("create_user_name")
            ? ""
            : resultSet->getString("create_user_name").c_str());

    return data;
}
