#include "stdafx.h"
#include "WaybillDetailDAO.h"
#include"WaybillDetailMapper.h"
std::string WaybillDeatailDAO::queryConditionBuilder(const WaybillQuery::Wrapper& query, SqlParams& params)
{
	//1=1 永远为真，不影响查询结果；
	//后面所有条件都可以统一用 AND xxx = ? 追加，不用判断“是不是第一个条件”，省去 WHERE 和 AND 的切换逻辑。
	//? 是预编译占位符，真正的值通过 params 传入，防止 SQL 注入，也让数据库可以复用执行计划。
	//push 的顺序必须与 ? 出现的顺序完全一致，否则参数会错位。
	stringstream sqlCondition;
	sqlCondition << " WHERE 1=1";
	if (query->waybillId) {

		sqlCondition << " AND `waybill_id`=? ";
		SQLPARAMS_PUSH(params, "ull", uint64_t, query->waybillId.getValue(0));
	}
	
	return sqlCondition.str();

}
//查询运单基本信息
PtrWaybillBaseInfoDO WaybillDeatailDAO::selectWaybillInfoWithCondition(const WaybillQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT waybill_id,waybill_number,waybill_status,lead_seal_number,"
		"order_no,fleet_name,driver_name,vehicle_number,payable_amount,w.route_name,w.remark FROM t_waybill w "
		"LEFT JOIN t_order o on o.order_id=w.order_id "
		"LEFT JOIN t_fleet f on f.fleet_id=w.fleet_id "
		"LEFT JOIN t_driver d on d.driver_id=w.driver_id "
		"LEFT JOIN t_vehicle v on v.vehicle_id=w.vehicle_id ";
	sql += queryConditionBuilder(query, params);
	sql += " ORDER BY w.waybill_id";
	return sqlSession->executeQueryOne<PtrWaybillBaseInfoDO>(sql, PtrWaybillBaseInfoMapper(), params);
}
// 查询货物信息列表
std::list<PtrWaybillGoodsDO> WaybillDeatailDAO::selectWaybillGoodsListWithCondition(const WaybillQuery::Wrapper& query)
{
	SqlParams params;

	string sql;
	sql= "SELECT g.waybill_id,g.waybill_goods_id,g.goods_type,g.goods_name,g.goods_unit,g.goods_quantity "
		"FROM t_waybill_goods g ";
	sql += queryConditionBuilder(query, params);

	sql +=" ORDER BY g.waybill_goods_id";

	return sqlSession->executeQuery<PtrWaybillGoodsDO>(
		sql, PtrWaybillGoodsMapper(), params);
}
//路线信息列表
std::list<PtrWaybillPathDO> WaybillDeatailDAO::selectWaybillPathListWithCondition(const WaybillQuery::Wrapper& query)
{
	SqlParams params;

	string sql;
	sql ="SELECT p.waybill_id,p.waybill_path_id,p.`type`,p.province_name,"
		"p.city_name,p.district_name,p.contact_phone "
		"FROM t_waybill_path p ";
	sql+= queryConditionBuilder(query, params);

	sql += " ORDER BY p.waybill_path_id";

	return sqlSession->executeQuery<PtrWaybillPathDO>(
		sql, PtrWaybillPathMapper(), params);
}