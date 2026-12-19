#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qiling
 @Date: 2026/11/21 16:30:00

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
#ifndef _NOTICE_EMPLOYEE_VIEW_DO_H_
#define _NOTICE_EMPLOYEE_VIEW_DO_H_
#include "NoticeDO.h"

/**
 * Notice view object for the employee list query.
 * Contains joined columns that are not part of table t_notice.
 */
class NoticeEmployeeViewDO : public NoticeDO
{
	// Joined notice type name
	MYSQL_SYNTHESIZE(string, noticeTypeName, NoticeTypeName);
	// Whether the current employee has read this notice
	MYSQL_SYNTHESIZE(bool, viewFlag, ViewFlag);
};

typedef std::shared_ptr<NoticeEmployeeViewDO> PtrNoticeEmployeeViewDO;

#endif // !_NOTICE_EMPLOYEE_VIEW_DO_H_
