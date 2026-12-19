#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:23:49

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
#ifndef _NOTICE_DAO_
#define _NOTICE_DAO_
#include "BaseDAO.h"
#include "../domain/do/NoticeDO.h"
#include "../domain/do/NoticeTypeDO.h"
#include "../domain/do/NoticeViewRecordDO.h"
#include "../domain/do/NoticeVisibleRangeDO.h"
#include "../domain/query/notice_announcement/noticeQuery.h"



/**
 * 数据库操作实现
 */
class noticeDAO : public BaseDAO
{
public:
	// 统计数据条数
	uint64_t count(const noticePageQuery::Wrapper& query, const PayloadDTO& payload);
	// 分页查询数据
	std::list<NoticeDO> selectWithPage(const noticePageQuery::Wrapper& query, const PayloadDTO& payload);
	// 通过ID查询数据
	PtrNoticeDO selectById(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::string& clientIp, const std::string& userAgent);
	// 写入浏览记录
	void addViewRecord(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::string& clientIp, const std::string& userAgent);
};
#endif // !_NOTICE_DAO_
