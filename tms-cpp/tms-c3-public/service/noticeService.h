#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:08:56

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
#ifndef _NOTICE_SERVICE_
#define _NOTICE_SERVICE_

#include "../domain/query/notice_announcement/noticeQuery.h"
#include "../domain/dto/notice_announcement/noticeDTO.h"

/**
 * 通知服务实现
 */
class noticeService
{
public:
	// 分页查询所有数据
	noticePageDTO::Wrapper listAll(const noticePageQuery::Wrapper& query, const PayloadDTO& payload);
	// 通过ID查询单个数据
	noticeDTO::Wrapper getById(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::string& clientIp, const std::string& userAgent);
};

#endif // !_NOTICE_SERVICE_

