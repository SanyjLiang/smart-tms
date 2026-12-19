#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _LMZ_LOADING_UNLOADING_MAPPER_
#define _LMZ_LOADING_UNLOADING_MAPPER_

#include "Mapper.h"
#include "domain/do/lmz/LoadingUnloadingDO.h"

/**
 * Maps one loading/unloading record. The column order must stay the same as
 * the SELECT list in WayBillDAO::GetLoadingUnloadingByNumber.
 */
class LoadingUnloadingMapper : public Mapper<LoadingUnloadingDO>
{
public:
	LoadingUnloadingDO mapper(ResultSet* resultSet) const override
	{
		LoadingUnloadingDO data;
		data.setPathId(resultSet->getInt64(1));
		data.setType(resultSet->isNull(2) ? 0 : resultSet->getInt(2));
		data.setAddress(getStringOrEmpty(resultSet, 3));
		data.setContactName(getStringOrEmpty(resultSet, 4));
		data.setContactPhone(getStringOrEmpty(resultSet, 5));
		data.setUpdateTime(getStringOrEmpty(resultSet, 6));
		return data;
	}

private:
	static string getStringOrEmpty(ResultSet* resultSet, int index)
	{
		if (resultSet->isNull(index))
		{
			return "";
		}
		return resultSet->getString(index);
	}
};

#endif // !_LMZ_LOADING_UNLOADING_MAPPER_