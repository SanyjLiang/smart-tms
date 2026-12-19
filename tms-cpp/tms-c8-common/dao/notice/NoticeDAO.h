#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 18:00:00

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
#ifndef _NOTICE_DAO_H_
#define _NOTICE_DAO_H_

#include "BaseDAO.h"
#include "domain/do/notice/NoticeDO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/notice/NoticeQuery.h"

#include <cstdint>
#include <list>
#include <string>

class NoticeDAO : public BaseDAO
{
private:
    std::string queryConditionBuilder(const NoticeQuery::Wrapper& query,
        const PayloadDTO& payload, std::uint64_t employeeId, SqlParams& params);

public:
    std::uint64_t count(const NoticeQuery::Wrapper& query, const PayloadDTO& payload,
        std::uint64_t employeeId);
    std::list<PtrNoticeDO> selectWithPage(const NoticeQuery::Wrapper& query, const PayloadDTO& payload,
        std::uint64_t employeeId, std::uint64_t pageSize, std::uint64_t offset);
    PtrNoticeDO selectById(std::uint64_t noticeId, const PayloadDTO& payload,
        std::uint64_t employeeId, bool lockForUpdate = false);
    bool hasEmployeeView(std::uint64_t noticeId, std::uint64_t employeeId);
};

#endif // !_NOTICE_DAO_H_
