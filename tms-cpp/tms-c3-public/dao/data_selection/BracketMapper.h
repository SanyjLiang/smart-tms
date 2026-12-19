/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 14:10:00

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
#ifndef _BRACKET_MAPPER_
#define _BRACKET_MAPPER_
#include "Mapper.h"
#include "domain/do/BracketDO.h"

// 把 t_bracket 的一行映射成 BracketDO，只取下拉需要的列
class BracketMapper : public Mapper<BracketDO>
{
public:
	BracketDO mapper(ResultSet* resultSet) const override
	{
		BracketDO data;
		data.setBracketId(resultSet->getUInt64("bracket_id"));
		data.setBracketNo(resultSet->getString("bracket_no"));
		data.setType(resultSet->getString("type"));
		data.setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};

// 同样的映射，返回 shared_ptr
class PtrBracketMapper : public Mapper<PtrBracketDO>
{
public:
	PtrBracketDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<BracketDO>();
		data->setBracketId(resultSet->getUInt64("bracket_id"));
		data->setBracketNo(resultSet->getString("bracket_no"));
		data->setType(resultSet->getString("type"));
		data->setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};

#endif // !_BRACKET_MAPPER_
