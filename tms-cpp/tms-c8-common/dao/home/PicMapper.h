#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:35:00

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
#ifndef _PIC_MAPPER_H_
#define _PIC_MAPPER_H_

#include "Mapper.h"
#include "domain/do/home/PicDO.h"

class PicMapper : public Mapper<PtrPicDO>
{
public:
	PtrPicDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<PicDO>();
		data->setPicId(resultSet->getUInt64("pic_id"));
		data->setType(resultSet->getInt("type"));
		data->setTitle(std::string(resultSet->getString("title")));
		data->setImgKey(std::string(resultSet->getString("img_key")));
		data->setEnableFlag(resultSet->getInt("enable_flag"));
		data->setSeq(resultSet->getInt("seq"));
		// Every string field is filled so that the getter never touches a null
		data->setStartTime(resultSet->isNull("start_time")
			? std::string()
			: std::string(resultSet->getString("start_time")));
		data->setEndTime(resultSet->isNull("end_time")
			? std::string()
			: std::string(resultSet->getString("end_time")));
		data->setCreateTime(resultSet->isNull("create_time")
			? std::string()
			: std::string(resultSet->getString("create_time")));
		return data;
	}
};

#endif // !_PIC_MAPPER_H_
