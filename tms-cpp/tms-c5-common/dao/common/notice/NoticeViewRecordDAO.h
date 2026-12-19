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
#ifndef _NOTICE_VIEW_RECORD_DAO_H_
#define _NOTICE_VIEW_RECORD_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include "domain/do/notice/NoticeViewRecordDO.h"

class NoticeViewRecordDAO : public BaseDAO
{
public:
    PtrNoticeViewRecordDO queryByNoticeAndEmployee(int64_t noticeId, int64_t employeeId);
    int insertViewRecord(const NoticeViewRecordDO& record);
    int updateViewRecord(const NoticeViewRecordDO& record);
};

#endif // !_NOTICE_VIEW_RECORD_DAO_H_
