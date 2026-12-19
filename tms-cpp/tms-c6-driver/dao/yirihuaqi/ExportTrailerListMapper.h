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
#ifndef _EXPORT_TRAILER_LIST_MAPPER_
#define _EXPORT_TRAILER_LIST_MAPPER_

#include "Mapper.h"
#include "domain/do/wan/BracketDO.h"

/**
 * Map one result set row into an BracketDO value.
 */
class ExportTrailerListMapper : public Mapper<BracketDO>
{
public:
	BracketDO mapper(ResultSet* resultSet) const override
	{
		BracketDO data;
		data.setBracketId(resultSet->getInt64(1));
		data.setBracketNo(resultSet->getString(2));
		data.setType(resultSet->getString(3));
		data.setNature(resultSet->getString(4));
		data.setWeight(resultSet->getString(5));
		data.setTonnage(resultSet->getString(6));
		data.setOwner(resultSet->getString(7));
		data.setAuditStatus(resultSet->getInt(8));
		data.setCreateTime(resultSet->getString(9));
		return data;
	}
};

/**
 * Map one result set row into an BracketDO smart pointer.
 */
class PtrExportTrailerListMapper : public Mapper<PtrBracketDO>
{
public:
	PtrBracketDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<BracketDO>();
		data->setBracketId(resultSet->getInt64(1));
		data->setBracketNo(resultSet->getString(2));
		data->setType(resultSet->getString(3));
		data->setNature(resultSet->getString(4));
		data->setWeight(resultSet->getString(5));
		data->setTonnage(resultSet->getString(6));
		data->setOwner(resultSet->getString(7));
		data->setAuditStatus(resultSet->getInt(8));
		data->setCreateTime(resultSet->getString(9));
		return data;
	}
};

#endif // !_EXPORT_TRAILER_LIST_MAPPER_
