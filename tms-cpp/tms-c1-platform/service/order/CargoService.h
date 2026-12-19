#pragma once
#ifndef _CARGOSERVICE_H_
#define _CARGOSERVICE_H_

#include "domain/query/order/BussinessTypeQuery.h"
#include "domain/query/order/CabientTypeQuery.h"
#include "domain/query/order/GoodsQuery.h"
#include "domain/dto/order/BusinessTypeOptionDTO.h"
#include "domain/dto/order/CabinetTypeOptionDTO.h"
#include "domain/dto/order/GoodsOptionDTO.h"

// 货物字典业务层：负责 DO 与 DTO 的转换、分页组装
class CargoService
{
public:
    // 查询业务类型列表
    oatpp::List<BusinessTypeOptionDTO::Wrapper> listBizType(const BussinessTypeQuery::Wrapper& query);
    // 查询柜型列表
    oatpp::List<CabinetTypeOptionDTO::Wrapper> listCabinet(const CabinetQuery::Wrapper& query);
    // 分页查询货物列表
    GoodsPageDTO::Wrapper pageGoods(const GoodsQuery::Wrapper& query);
};

#endif // !_CARGOSERVICE_H_