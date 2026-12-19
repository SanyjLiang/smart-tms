#pragma once
#ifndef _WAYBILL_DAO_
#define _WAYBILL_DAO_

#include "BaseDAO.h"
#include "domain/do/waybill/WaybillDO.h"
#include "domain/do/waybill/WaybillReceiveCostDO.h"
#include "domain/do/waybill/WaybillCostDO.h"
#include "domain/do/common/CostItemDO.h"
#include "domain/query/waybill/WaybillListQuery.h"
#include "WaybillListMapper.h"
#include <cstdint>
#include <list>
#include <string>


class WaybillDAO : public BaseDAO
{
public:
	// 运单列表：总数 / 分页数据
	uint64_t count(const WaybillListQuery::Wrapper& query, int64_t enterpriseId);
	std::list<PtrWaybillListRow> selectWithPage(const WaybillListQuery::Wrapper& query,
		int64_t enterpriseId, uint64_t offset, uint64_t limit);

	// t_waybill
	PtrWaybillDO selectWaybill(int64_t waybillId, int64_t enterpriseId);
	// t_shipper
	std::string selectShipperShortName(int64_t shipperId, int64_t enterpriseId);
	// t_vehicle
	std::string selectVehicleNumber(int64_t vehicleId, int64_t enterpriseId);
	// t_cost_item
	std::list<PtrCostItemDO> selectCostItems(int costItemType);
	// t_waybill_receive_cost
	std::list<PtrWaybillReceiveCostDO> selectReceiveCosts(int64_t waybillId);
	// t_waybill_cost
	std::list<PtrWaybillCostDO> selectPayableCosts(int64_t waybillId);
	// t_waybill_path
	int countPathByType(const std::string& waybillId, int type);

	
	// 完成运单
	bool finishWaybill(int64_t waybillId, int64_t enterpriseId, const std::string& completeTime);

	// ===== 费用模块（对齐 c8）=====
	bool existsWaybill(int64_t waybillId, int64_t enterpriseId);
	int  updateCostItem(int64_t waybillId, int64_t waybillCostId, double amount,
		const std::string& remark, const std::string& now);
	int  updateReceiveCostItem(int64_t waybillId, int64_t waybillReceiveCostId, double amount,
		const std::string& remark, const std::string& now);
	int  updateWaybillTotals(int64_t waybillId, double payableAmount, double receiveAmount,
		double profitAmount, const std::string& now);

	// 事务包装（供 Service 使用）
	void beginTransaction();
	void commitTransaction();
	void rollbackTransaction();

};

#endif // !_WAYBILL_DAO_
