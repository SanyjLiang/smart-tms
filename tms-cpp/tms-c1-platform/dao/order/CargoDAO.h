#pragma once
#ifndef _CARGODAO_H_
#define _CARGODAO_H_

#include "BaseDAO.h"
#include "domain/do/order/BussinessTypeDO.h"
#include "domain/do/order/CabinetDO.h"
#include "domain/do/order/GoodsDO.h"
#include "domain/query/order/BussinessTypeQuery.h"
#include "domain/query/order/CabientTypeQuery.h"
#include "domain/query/order/GoodsQuery.h"

// 货物字典数据访问层
class CargoDAO : public BaseDAO
{
private:
    // 业务类型列表查询条件
    std::string bizTypeCondition(const BussinessTypeQuery::Wrapper& query, SqlParams& params);
    // 柜型列表查询条件
    std::string cabinetCondition(const CabinetQuery::Wrapper& query, SqlParams& params);
    // 货物列表查询条件
    std::string goodsCondition(const GoodsQuery::Wrapper& query, SqlParams& params);
public:
    // 查询业务类型列表
    std::list<PtrBussinessTypeDO> listBizType(const BussinessTypeQuery::Wrapper& query);
    // 查询柜型列表
    std::list<PtrCabinetDO> listCabinet(const CabinetQuery::Wrapper& query);
    // 统计货物条数
    uint64_t countGoods(const GoodsQuery::Wrapper& query);
    // 查询货物当前页
    std::list<PtrGoodsDO> pageGoods(const GoodsQuery::Wrapper& query);
};

#endif // !_CARGODAO_H_