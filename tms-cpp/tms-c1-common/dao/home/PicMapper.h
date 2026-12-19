#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "Mapper.h"
#include "../../domain/do/file/PicDO.h"

class PicMapper : public Mapper<PicDO> {
public:
    PicDO mapper(ResultSet* resultSet) const override {
        PicDO data;
        data.setPicId(resultSet->getInt64(1));
        data.setType(resultSet->getInt(2));
        data.setEnterpriseId(resultSet->getInt64(3));
        data.setTitle(resultSet->getString(4));
        data.setRemark(resultSet->isNull(5) ? std::string("") : std::string(resultSet->getString(5)));
        data.setImgKey(resultSet->getString(6));
        data.setEnableFlag(resultSet->getInt(7));
        data.setSeq(resultSet->getInt(8));
        data.setStartTime(resultSet->getString(9));
        data.setEndTime(resultSet->getString(10));
        data.setUpdateTime(resultSet->getString(11));
        data.setCreateTime(resultSet->getString(12));
        data.setCreateUserId(resultSet->getInt64(13));
        data.setCreateUserName(resultSet->isNull(14) ? std::string("") : std::string(resultSet->getString(14)));
        return data;
    }
};