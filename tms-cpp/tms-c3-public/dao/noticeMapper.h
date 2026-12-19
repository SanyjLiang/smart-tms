#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:21:55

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

#include "Mapper.h"
#include "../domain/do/NoticeDO.h"

/**
 * 字段匹配映射
 */
class noticeListMapper : public Mapper<NoticeDO>
{
public:
	NoticeDO mapper(ResultSet* resultSet) const override
	{
		NoticeDO data;
		data.setNoticeId(resultSet->getUInt64(1));
		data.setTitle(resultSet->getString(2));
		data.setPublishTime(resultSet->getString(3));
		data.setNoticeTypeId(resultSet->getUInt64(4));
		data.setAuthor(resultSet->getString(5));
		return data;
	}
};
class PtrnoticeMapper :public Mapper<PtrNoticeDO>
{
public:
	PtrNoticeDO mapper(ResultSet* resultSet)const override 
	{
		auto data = std::make_shared<NoticeDO>();
		data->setNoticeId(resultSet->getUInt64(1));
		data->setTitle(resultSet->getString(2));
		data->setPublishTime(resultSet->getString(3));
		data->setContentText(resultSet->getString(4));
		data->setAuthor(resultSet->getString(5));
		data->setNoticeTypeId(resultSet->getUInt64(6));
		data->setAttachment(resultSet->getString(7));
		return data;
	}
};
#endif // !_NOTICE_MAPPER_