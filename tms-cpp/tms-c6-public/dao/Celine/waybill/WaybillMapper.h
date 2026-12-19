#pragma once

#ifndef _WAYBILLMAPPER_H_
#define _WAYBILLMAPPER_H_

#include "Mapper.h"
#include "domain/do/Celine/WaybillDO.h"

/**
 * 结果集 → 运单 DO 的映射器
 */
class WaybillMapper : public Mapper<PtrWaybillDO>
{
public:
	PtrWaybillDO mapper(ResultSet* resultSet) const override
	{
		auto waybill = std::make_shared<WaybillDO>();
		waybill->setWaybillId(resultSet->getInt64("waybill_id"));
		waybill->setWaybillNumber(resultSet->getString("waybill_number"));
		waybill->setLoadTime(resultSet->getString("load_time"));
        //判空
		if (!resultSet->isNull("unload_time")) {
			waybill->setUnloadTime(resultSet->getString("unload_time"));
		}
		waybill->setWaybillStatus(resultSet->getInt("waybill_status"));
		return waybill;
	}
};

#endif // !_WAYBILLMAPPER_H_
