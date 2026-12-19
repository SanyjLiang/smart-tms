/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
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
#ifndef _NOTICE_DAO_H_
#define _NOTICE_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <list>
#include "domain/do/notice/NoticeEmployeeViewDO.h"
#include "domain/query/common/notice/NoticeEmployeeQuery.h"
#include "domain/do/notice/NoticeDO.h"

class NoticeDAO : public BaseDAO
{
public:
    uint64_t countForEmployee(const NoticeEmployeeQuery::Wrapper& query, int64_t enterpriseId,
    int64_t employeeId, int64_t departmentId, const std::list<int64_t>& departmentIds);
    std::list<PtrNoticeEmployeeViewDO> selectForEmployee(const NoticeEmployeeQuery::Wrapper& query,
    int64_t enterpriseId, int64_t employeeId, int64_t departmentId, const std::list<int64_t>& departmentIds);
    PtrNoticeDO queryVisibleById(int64_t noticeId, int64_t enterpriseId, int64_t employeeId,
    int64_t departmentId, const std::list<int64_t>& departmentIds);
    int incrementViewCount(int64_t noticeId, bool newUser);
};

#endif // !_NOTICE_DAO_H_
