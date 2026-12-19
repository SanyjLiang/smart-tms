/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/29 14:30:00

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
#include "stdafx.h"
#include "DriverDAO.h"

namespace
{
	// Only the two columns needed by the waybill detail are read
	class DriverNameMapper : public Mapper<PtrDriverDO>
	{
	public:
		PtrDriverDO mapper(ResultSet* resultSet) const override
		{
			auto data = std::make_shared<DriverDO>();
			data->setDriverId(resultSet->getUInt64(1));
			data->setDriverName(resultSet->getString(2));
			data->setTelephone(resultSet->getString(3));
			return data;
		}
	};
}

PtrDriverDO DriverDAO::selectNameAndTelephoneById(int64_t driverId)
{
	// Explicit column list is required, SELECT * would break the result mapper
	const std::string sql =
		"SELECT driver_id,driver_name,telephone FROM t_driver WHERE driver_id=?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, driverId);

	return sqlSession->executeQueryOne<PtrDriverDO>(sql, DriverNameMapper(), params);
}