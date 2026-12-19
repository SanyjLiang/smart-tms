#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/24 15:40:00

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
#ifndef _DRIVER_BANK_MAPPER_H_
#define _DRIVER_BANK_MAPPER_H_

#include "Mapper.h"
#include "domain/do/driverbank/DriverBankDO.h"

// Row mapper: only the columns needed by the name list query are mapped
class DriverBankMapper : public Mapper<PtrDriverBankDO>
{
public:
	PtrDriverBankDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<DriverBankDO>();
		data->setBankId(resultSet->getUInt64("bank_id"));
		data->setBankName(resultSet->getString("bank_name"));
		return data;
	}
};

#endif // !_DRIVER_BANK_MAPPER_H_
