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
#ifndef _LMZ_WAYBILL_NUMBER_MAPPER_
#define _LMZ_WAYBILL_NUMBER_MAPPER_

#include "Mapper.h"

/**
 * Reads the waybill number, which is the value stored in
 * t_waybill_path.waybill_id.
 */
class WaybillNumberMapper : public Mapper<string>
{
public:
	string mapper(ResultSet* resultSet) const override
	{
		return resultSet->getString(1);
	}
};

#endif // !_LMZ_WAYBILL_NUMBER_MAPPER_