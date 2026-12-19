#include "stdafx.h"
#include "service/order/CargoService.h"
#include "dao/order/CargoDAO.h"

// 查询业务类型列表
oatpp::List<BusinessTypeOptionDTO::Wrapper> CargoService::listBizType(const BussinessTypeQuery::Wrapper& query)
{
    auto result = oatpp::List<BusinessTypeOptionDTO::Wrapper>::createShared();

    CargoDAO dao;
    std::list<PtrBussinessTypeDO> rows = dao.listBizType(query);

    for (auto& sub : rows)
    {
        auto dto = BusinessTypeOptionDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub,
            businessTypeId, BusinessTypeId,
            businessTypeName, BusinessTypeName);
        result->push_back(dto);
    }

    return result;
}

// 查询柜型列表
oatpp::List<CabinetTypeOptionDTO::Wrapper> CargoService::listCabinet(const CabinetQuery::Wrapper& query)
{
    auto result = oatpp::List<CabinetTypeOptionDTO::Wrapper>::createShared();

    CargoDAO dao;
    std::list<PtrCabinetDO> rows = dao.listCabinet(query);

    for (auto& sub : rows)
    {
        auto dto = CabinetTypeOptionDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub,
            cabinetId, CabinetId,
            cabinetName, CabinetName);
        result->push_back(dto);
    }

    return result;
}

// 分页查询货物列表
GoodsPageDTO::Wrapper CargoService::pageGoods(const GoodsQuery::Wrapper& query)
{
    auto pages = GoodsPageDTO::createShared();
    pages->pageIndex = query->pageIndex;
    pages->pageSize = query->pageSize;

    CargoDAO dao;
    uint64_t count = dao.countGoods(query);
    if (count <= 0)
    {
        return pages;
    }

    pages->total = v_int64((int64_t)count);
    pages->calcPages();

    std::list<PtrGoodsDO> rows = dao.pageGoods(query);
    for (auto& sub : rows)
    {
        auto dto = GoodsOptionDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub,
            goodsId, GoodsId,
            goodsName, GoodsName,
            goodsType, GoodsType);
        pages->addData(dto);
    }

    return pages;
}