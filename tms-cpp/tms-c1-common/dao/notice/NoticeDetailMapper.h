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
#include "../../domain/do/notice/NoticeDO.h"

// Notice detail mapping. SQL column order:
// notice_id,title,notice_type_id,publish_time,author,content_text,attachment
class NoticeDetailMapper : public Mapper<NoticeDO>
{
public:
    NoticeDO mapper(ResultSet* resultSet) const override
    {
        NoticeDO data;
        data.setNoticeId(resultSet->getUInt64(1));
        data.setTitle(resultSet->getString(2));
        data.setNoticeTypeId(resultSet->getUInt64(3));
        data.setPublishTime(resultSet->getString(4));
        data.setAuthor(resultSet->isNull(5) ? std::string("") : std::string(resultSet->getString(5)));
        data.setContentText(resultSet->getString(6));
        data.setAttachment(resultSet->isNull(7) ? std::string("") : std::string(resultSet->getString(7)));
        return data;
    }
};
