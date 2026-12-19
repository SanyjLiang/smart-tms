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
#ifndef _LMZ_SHIPPER_NAME_MAPPER_
#define _LMZ_SHIPPER_NAME_MAPPER_

#include "Mapper.h"
#include "domain/do/lmz/ShipperNameDO.h"

/**
 * Maps one shipper name row: id, short name and the full name joined from
 * t_oa_enterprise.
 */
class ShipperNameMapper : public Mapper<ShipperNameDO>
{
public:
	ShipperNameDO mapper(ResultSet* resultSet) const override
	{
		ShipperNameDO data;
		data.setShipperId(resultSet->getInt64(1));
		data.setShortName(resultSet->isNull(2) ? "" : resultSet->getString(2));
		data.setFullName(resultSet->isNull(3) ? "" : resultSet->getString(3));
		return data;
	}
};

#endif // !_LMZ_SHIPPER_NAME_MAPPER_