#pragma once
#include "BaseDAO.h"

#include "domain/query/waybill/WaybillQuery.h"
#include "domain/do/waybill/WaybillDO.h"
#include "domain/do/waybill/WaybillVoucherDO.h"

#include <cstdint>

class HandleRecordDAO : public BaseDAO
{
private:
	// Build the WHERE clause of the load / unload record list query
	std::string queryListConditionBuilder(const GoodsHandleRecordListQuery::Wrapper& query, SqlParams& params);
	// Build the WHERE clause of the load / unload record detail query
	std::string queryDetailConditionBuilder(const GoodsHandleRecordDetailQuery::Wrapper& query, SqlParams& params);

public:
	// Query the load / unload records of one waybill, the type filter is optional
	std::list<PtrWaybillVoucherDO> selectWaybillVoucherListWithCondition(const GoodsHandleRecordListQuery::Wrapper& query);

	// Query one load / unload record by its voucher id
	PtrWaybillVoucherDO selectWaybillVoucherWithCondition(const GoodsHandleRecordDetailQuery::Wrapper& query);

	// Query the waybill that owns the voucher, only the pound weight columns are used
	PtrWaybillDO selectWaybillById(int64_t waybillId);
};
