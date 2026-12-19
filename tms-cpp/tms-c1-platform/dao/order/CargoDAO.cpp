#include "stdafx.h"
#include "dao/order/CargoDAO.h"
#include "dao/order/BussinessTypeMapper.h"
#include "dao/order/CabinetMapper.h"
#include "dao/order/GoodsMapper.h"

// 业务类型列表查询条件：对齐 c8 契约，无业务查询参数
std::string CargoDAO::bizTypeCondition(const BussinessTypeQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sql;
    sql << " WHERE deleted_flag = 0 AND disabled_flag = 0";
    (void)query;
    (void)params;
    return sql.str();
}

// 柜型列表查询条件：对齐 c8 契约，无业务查询参数
std::string CargoDAO::cabinetCondition(const CabinetQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sql;
    sql << " WHERE deleted_flag = 0 AND disabled_flag = 0";
    (void)query;
    (void)params;
    return sql.str();
}

// 货物列表查询条件：仅按名称关键词包含匹配
std::string CargoDAO::goodsCondition(const GoodsQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sql;
    sql << " WHERE deleted_flag = 0";

    if (query->goodsKeyword && !query->goodsKeyword->empty())
    {
        sql << " AND goods_name LIKE CONCAT('%',?,'%')";
        SQLPARAMS_PUSH(params, "s", std::string, query->goodsKeyword.getValue(""));
    }

    return sql.str();
}

// 查询业务类型列表
std::list<PtrBussinessTypeDO> CargoDAO::listBizType(const BussinessTypeQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT business_type_id, business_type_name, business_type_code, enterprise_id, trip_type, default_flag, disabled_flag, deleted_flag, create_user_id, create_user_name, create_time, update_time FROM t_material_business_type ";
    sql += bizTypeCondition(query, params);
    sql += " ORDER BY default_flag DESC, business_type_id ASC";
    return sqlSession->executeQuery<PtrBussinessTypeDO>(sql, BussinessTypeMapper(), params);
}

// 查询柜型列表
std::list<PtrCabinetDO> CargoDAO::listCabinet(const CabinetQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT cabinet_id, cabinet_name, enterprise_id, tare, default_flag, disabled_flag, deleted_flag, create_user_id, create_user_name, create_time, update_time FROM t_material_cabinet ";
    sql += cabinetCondition(query, params);
    sql += " ORDER BY default_flag DESC, cabinet_id ASC";
    return sqlSession->executeQuery<PtrCabinetDO>(sql, CabinetMapper(), params);
}

// 统计货物条数
uint64_t CargoDAO::countGoods(const GoodsQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_material_goods ";
    sql += goodsCondition(query, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

// 查询货物当前页
std::list<PtrGoodsDO> CargoDAO::pageGoods(const GoodsQuery::Wrapper& query)
{
    SqlParams params;

    uint64_t pageIndex = 1;
    uint64_t pageSize = 10;
    if (query->pageIndex) pageIndex = query->pageIndex.getValue(1);
    if (query->pageSize) pageSize = query->pageSize.getValue(10);
    if (pageIndex < 1) pageIndex = 1;
    if (pageSize < 1) pageSize = 10;
    if (pageSize > 100) pageSize = 100;

    std::string sql = "SELECT goods_id, enterprise_id, goods_name, goods_type, sort, deleted_flag, create_user_id, create_user_name, create_time, update_time FROM t_material_goods ";
    sql += goodsCondition(query, params);
    sql += " ORDER BY sort ASC, goods_id DESC ";
    sql += " LIMIT " + std::to_string((pageIndex - 1) * pageSize) + "," + std::to_string(pageSize);
    return sqlSession->executeQuery<PtrGoodsDO>(sql, GoodsMapper(), params);
}