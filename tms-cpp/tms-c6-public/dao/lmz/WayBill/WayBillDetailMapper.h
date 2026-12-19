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
#ifndef _LMZ_WAYBILL_DETAIL_MAPPER_
#define _LMZ_WAYBILL_DETAIL_MAPPER_

#include "Mapper.h"
#include "domain/do/lmz/WaybillDetailDO.h"

/**
 * Maps the joined waybill detail row. The column order must stay the same
 * as the SELECT list in WayBillDAO::GetWayBillDetailById.
 */
class WayBillDetailMapper : public Mapper<WaybillDetailDO>
{
public:
	WaybillDetailDO mapper(ResultSet* resultSet) const override
	{
		WaybillDetailDO data;
		data.setWaybillId(resultSet->getInt64(1));
		data.setOrderId(resultSet->getInt64(2));
		data.setShipperName(getStringOrEmpty(resultSet, 3));
		data.setBusinessTime(getStringOrEmpty(resultSet, 4));
		data.setSettleMode(getIntOrZero(resultSet, 5));
		data.setSettleType(getIntOrZero(resultSet, 6));
		data.setDriverName(getStringOrEmpty(resultSet, 7));
		data.setVehicleNo(getStringOrEmpty(resultSet, 8));
		data.setAuditStatus(getIntOrZero(resultSet, 9));
		data.setWaybillStatus(getIntOrZero(resultSet, 10));
		data.setLoadingPlace(getStringOrEmpty(resultSet, 11));
		data.setUnloadingPlace(getStringOrEmpty(resultSet, 12));
		data.setWaybillAmount(resultSet->isNull(13) ? 0.0 : resultSet->getDouble(13));
		data.setCreateUser(getStringOrEmpty(resultSet, 14));
		data.setCreateTime(getStringOrEmpty(resultSet, 15));
		return data;
	}

private:
	// JOIN may produce NULL for the optional side, keep the DO never null
	static string getStringOrEmpty(ResultSet* resultSet, int index)
	{
		if (resultSet->isNull(index))
		{
			return "";
		}
		return resultSet->getString(index);
	}

	static int getIntOrZero(ResultSet* resultSet, int index)
	{
		if (resultSet->isNull(index))
		{
			return 0;
		}
		return resultSet->getInt(index);
	}
};

#endif // !_LMZ_WAYBILL_DETAIL_MAPPER_