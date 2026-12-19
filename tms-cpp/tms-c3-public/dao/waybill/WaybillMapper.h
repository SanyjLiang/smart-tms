#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/27 20:15:00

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
#ifndef _WAYBILL_MAPPER_
#define _WAYBILL_MAPPER_

#include "Mapper.h"
#include "../../domain/do/WaybillDO.h"

/**
 * Result mapper of the waybill status query.
 * The query only selects the primary key and the waybill status column,
 * so that the existence check of a waybill stays cheap.
 */
class WaybillStatusMapper : public Mapper<PtrWaybillDO>
{
public:
	PtrWaybillDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillDO>();
		data->setWaybillId(resultSet->getUInt64(1));
		data->setWaybillStatus(resultSet->getInt(2));
		return data;
	}
};

#endif // !_WAYBILL_MAPPER_
