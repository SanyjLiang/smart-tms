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
#include <string>

// Notice list row for the c8 response:
// noticeId,title,noticeTypeId,publishTime,author
struct NoticeListRow
{
    uint64_t noticeId = 0;
    std::string title;
    uint64_t noticeTypeId = 0;
    std::string publishTime;
    std::string author;
};

class NoticeMapper : public Mapper<NoticeListRow>
{
public:
    NoticeListRow mapper(ResultSet* resultSet) const override
    {
        NoticeListRow data;
        data.noticeId = resultSet->getUInt64(1);
        data.title = resultSet->getString(2);
        data.noticeTypeId = resultSet->getUInt64(3);
        data.publishTime = resultSet->getString(4);
        data.author = resultSet->getString(5);
        return data;
    }
};
