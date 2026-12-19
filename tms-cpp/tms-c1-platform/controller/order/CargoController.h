#pragma once
#ifndef _CARGOCONTROLLER_H_
#define _CARGOCONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/order/BussinessTypeQuery.h"
#include "domain/query/order/CabientTypeQuery.h"
#include "domain/query/order/GoodsQuery.h"
#include "domain/vo/order/CargoVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("cargo.tag")

class CargoController : public oatpp::web::server::api::ApiController
{
    // 定义控制器访问入口
    API_ACCESS_DECLARE(CargoController);
public: // 定义接口
    // 获取业务类型名称列表
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("cargo.biz-type.summary"), queryBusinessTypes, BussinessTypeQuery, BusinessTypesJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/order/query-business-types", queryBusinessTypes, BussinessTypeQuery, executeQueryBizTypeList(query, authObject->getPayload()));

    // 获取柜型名称列表
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("cargo.cabinet.summary"), queryCabinetTypes, CabinetQuery, CabinetTypesJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/order/query-cabinet-types", queryCabinetTypes, CabinetQuery, executeQueryCabinetList(query, authObject->getPayload()));

    // 获取货物名称列表（条件与分页）
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("cargo.goods.summary"), queryGoods, GoodsQuery, GoodsPageJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/order/query-goods", queryGoods, GoodsQuery, executeQueryAllGoods(query, authObject->getPayload()));
private: // 定义接口执行函数
    BusinessTypesJsonVO::Wrapper executeQueryBizTypeList(const BussinessTypeQuery::Wrapper& query, const PayloadDTO& payload);
    CabinetTypesJsonVO::Wrapper executeQueryCabinetList(const CabinetQuery::Wrapper& query, const PayloadDTO& payload);
    GoodsPageJsonVO::Wrapper executeQueryAllGoods(const GoodsQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_CARGOCONTROLLER_H_