/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 15:00:00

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
#ifndef _DELETE_TRAILER_MAPPER_
#define _DELETE_TRAILER_MAPPER_

#include "Mapper.h"
#include "domain/do/wan/BracketDO.h"

/**
 * Map one result set row into a BracketDO value.
 */
class DeleteTrailerMapper : public Mapper<BracketDO>
{
public:
	BracketDO mapper(ResultSet* resultSet) const override
	{
		BracketDO data;
		data.setBracketId(resultSet->getInt64(1));
		data.setEnterpriseId(resultSet->getInt64(2));
		data.setBracketNo(resultSet->getString(3));
		data.setType(resultSet->getString(4));
		data.setNature(resultSet->getString(5));
		data.setOwner(resultSet->getString(6));
		data.setAuditStatus(resultSet->getInt(7));
		data.setDeletedFlag(resultSet->getInt(8));
		data.setCreateTime(resultSet->getString(9));
		data.setUpdateTime(resultSet->getString(10));
		return data;
	}
};

/**
 * Map one result set row into a BracketDO smart pointer.
 */
class PtrDeleteTrailerMapper : public Mapper<PtrBracketDO>
{
public:
	PtrBracketDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<BracketDO>();
		data->setBracketId(resultSet->getInt64(1));
		data->setEnterpriseId(resultSet->getInt64(2));
		data->setBracketNo(resultSet->getString(3));
		data->setType(resultSet->getString(4));
		data->setNature(resultSet->getString(5));
		data->setOwner(resultSet->getString(6));
		data->setAuditStatus(resultSet->getInt(7));
		data->setDeletedFlag(resultSet->getInt(8));
		data->setCreateTime(resultSet->getString(9));
		data->setUpdateTime(resultSet->getString(10));
		return data;
	}
};

#endif // !_DELETE_TRAILER_MAPPER_
