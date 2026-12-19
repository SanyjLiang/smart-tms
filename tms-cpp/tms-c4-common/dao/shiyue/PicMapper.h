#pragma once
#ifndef _PIC_MAPPER_
#define _PIC_MAPPER_

#include "Mapper.h"
#include "domain/do/shiyue/PicDO.h"

class PicMapper : public Mapper<PtrPicDO>
{
public:
    PtrPicDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<PicDO>();
        data->setPicId(resultSet->getInt64("pic_id"));
        data->setType(resultSet->getInt("type"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setTitle(resultSet->getString("title"));
        data->setRemark(
            resultSet->isNull("remark")
                ? std::string()
                : resultSet->getString("remark").asStdString()
        );
        data->setImgKey(resultSet->getString("img_key"));
        data->setEnableFlag(resultSet->getUInt("enable_flag"));
        data->setSeq(resultSet->getUInt("seq"));
        data->setStartTime(resultSet->getString("start_time"));
        data->setEndTime(resultSet->getString("end_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setCreateUserId(resultSet->getInt64("create_user_id"));
        data->setCreateUserName(
            resultSet->isNull("create_user_name")
                ? std::string()
                : resultSet->getString("create_user_name").asStdString()
        );
        return data;
    }
};

#endif // !_PIC_MAPPER_
