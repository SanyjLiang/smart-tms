#include "stdafx.h"
#include "AreaService.h"
#include "dao/data_selection/AreaDAO.h"

AreaJsonVO::Wrapper AreaService::queryAreaChildren(const AreaQuery::Wrapper& query)
{
    AreaDAO dao;
    auto doList = dao.selectByParentCode(query);

    auto rows = oatpp::List<Object<AreaVO>>::createShared();
    for (auto one : doList)
    {
        auto vo = AreaVO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(vo, one,
            areaCode, AreaCode,
            areaName, AreaName,
            subCount, SubCount);
        rows->push_back(vo);
    }

    auto result = AreaJsonVO::createShared();
    result->success(rows);
    return result;
}
