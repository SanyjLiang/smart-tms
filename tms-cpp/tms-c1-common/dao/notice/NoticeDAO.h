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
#include "BaseDAO.h"
#include "NoticeMapper.h"
#include "../../domain/query/notice/NoticeQuery.h"
#include "../../domain/do/notice/NoticeDO.h"
#include <list>

class NoticeDAO : public BaseDAO
{
private:
    // Shared list conditions. employeeId is only used by the visibility-range rule.
    std::string queryConditionBuilder(const NoticeQuery::Wrapper& query,
        const std::string& enterpriseId, int employeeId, SqlParams& params);
public:
    uint64_t count(const NoticeQuery::Wrapper& query,
        const std::string& enterpriseId, int employeeId);
    std::list<NoticeListRow> selectWithPage(const NoticeQuery::Wrapper& query,
        const std::string& enterpriseId, int employeeId,
        uint64_t offset, uint64_t limit);
    NoticeDO queryById(uint64_t noticeId);
};
