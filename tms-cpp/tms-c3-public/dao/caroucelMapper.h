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
#ifndef _CAROUCEL_MAPPER_
#define _CAROUCEL_MAPPER_

#include "Mapper.h"
#include "../domain/do/PicDO.h"

/**
 * 表字段匹配映射
 */
class caroucelMapper : public Mapper<PicDO>
{
public:
	PicDO mapper(ResultSet* resultSet) const override
	{
		PicDO data;
		data.setPicId(resultSet->getUInt64(1));
		data.setTitle(resultSet->getString(2));
		data.setImgKey(resultSet->getString(3));
		data.setSeq(resultSet->getUInt(4));
		return data;
	}
};

#endif // !_CAROUCEL_MAPPER_