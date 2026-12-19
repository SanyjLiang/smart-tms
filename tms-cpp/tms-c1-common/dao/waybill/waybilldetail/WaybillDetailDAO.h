#pragma once
#include "BaseDAO.h"

#include "domain/query/waybill/WaybillQuery.h"
#include "domain/do/waybill/WaybillDO.h"
#include "domain/do/order/OrderDO.h"
#include"domain/do/fleet/FleetDO.h"
#include"domain/do/dataSelection/DriverDO.h"
#include"domain/do/waybill/WaybillGoodsDO.h"
#include"domain/do/waybill/WaybillPathDO.h"
#include"domain/do/waybill/WaybillBaseInfoDO.h"

class WaybillDeatailDAO : public BaseDAO
{
private:
	std::string queryConditionBuilder(const WaybillQuery::Wrapper& query, SqlParams& params);
public:

	//查询运单基本信息
	PtrWaybillBaseInfoDO selectWaybillInfoWithCondition(const WaybillQuery::Wrapper& query);
	// 查询货物信息列表
	std::list<PtrWaybillGoodsDO> selectWaybillGoodsListWithCondition(const WaybillQuery::Wrapper& query);
	//路线信息列表
	std::list<PtrWaybillPathDO> selectWaybillPathListWithCondition(const WaybillQuery::Wrapper& query);
	

};