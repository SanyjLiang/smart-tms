#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/28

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

#include "BaseDAO.h"
#include "domain/do/notice/NoticeDO.h"
#include <cstdint>
#include <list>
#include <string>

class NoticeDAO : public BaseDAO
{
public:
    // 统计符合可见范围及筛选条件的公告总数。
    std::uint64_t countVisibleList(std::int64_t enterpriseId, std::int32_t noticePushType,
                                   std::int64_t employeeId, const std::string& title,
                                   std::uint64_t noticeTypeId);

    // 企业和员工编号来自登录身份。司机端传入员工编号 0。
    std::list<PtrNoticeDO> selectVisibleList(std::int64_t enterpriseId, std::int32_t noticePushType,
                                            std::int64_t employeeId, const std::string& title,
                                            std::uint64_t noticeTypeId, std::uint64_t pageSize,
                                            std::uint64_t offset);

    // 详情沿用列表的可见范围。查不到记录时返回空指针。
    PtrNoticeDO selectVisibleById(std::int64_t enterpriseId, std::int32_t noticePushType,
                                  std::int64_t employeeId, std::int64_t noticeId);
};
