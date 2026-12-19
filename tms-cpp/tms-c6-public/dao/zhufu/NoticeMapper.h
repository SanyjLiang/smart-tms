#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/29 10:00:00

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
#ifndef _NOTICE_MAPPER_
#define _NOTICE_MAPPER_

#include <string>
#include "Mapper.h"
#include "../../domain/do/zhufu/t_noticeDO.h"

/**
 * Row mapper for the notice list columns of t_notice.
 * Column order: notice_id, notice_type_id, title, publish_time, author.
 */
class NoticeMapper : public Mapper<t_noticeDO>
{
public:
	t_noticeDO mapper(ResultSet* resultSet) const override
	{
		t_noticeDO data;
		data.setNoticeId(resultSet->isNull(1) ? std::string() : std::string(resultSet->getString(1)));
		data.setNoticeTypeId(resultSet->isNull(2) ? std::string() : std::string(resultSet->getString(2)));
		data.setTitle(resultSet->isNull(3) ? std::string() : std::string(resultSet->getString(3)));
		data.setPublishTime(resultSet->isNull(4) ? std::string() : std::string(resultSet->getString(4)));
		data.setAuthor(resultSet->isNull(5) ? std::string() : std::string(resultSet->getString(5)));
		return data;
	}
};

#endif // !_NOTICE_MAPPER_
