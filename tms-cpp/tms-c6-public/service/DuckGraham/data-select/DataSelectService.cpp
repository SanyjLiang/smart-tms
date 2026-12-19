#include "stdafx.h"
#include "DataSelectService.h"
#include "dao/DuckGraham/data-select/DataSelectDAO.h"
#include "dao/hermir/ReadQuery.h"
#include <algorithm>
#include <stdexcept>

InTransitCostItemListVO::Wrapper DataSelectService::getInTransitCostItemList(const DataSelectQuery::Wrapper& query)
{
    if (!query)
    {
        throw std::invalid_argument("cost category query is required");
    }

    // Count UTF-8 characters so that one Chinese character counts as one
    const auto charCount = [](const std::string& text)
    {
        return std::count_if(text.begin(), text.end(),
            [](unsigned char ch) { return (ch & 0xc0) != 0x80; });
    };
    const std::string keywords = query->keywords.getValue("");
    if (charCount(keywords) > 200)
    {
        throw std::invalid_argument("keywords must be at most 200 characters");
    }
    if (query->costType.getValue(0) < 0)
    {
        throw std::invalid_argument("costType must not be negative");
    }
    if (query->payMode.getValue(0) < 0)
    {
        throw std::invalid_argument("payMode must not be negative");
    }

    auto vo = InTransitCostItemListVO::createShared();
    vo->data = {}; // Clear the sample data defined in constructor

    hermir::requireDatabase();
    DataSelectDAO dao;
    std::list<CarCostCategoryDO> result = dao.selectCostCategories(query);

    for (CarCostCategoryDO& sub : result)
    {
        auto dto = InTransitCostItemDTO::createShared();
        // Map the DO fields to the DTO
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, categoryId, CategoryId, categoryName, CategoryName,
            costType, CostType, payMode, PayMode, sort, Sort);
        vo->data->push_back(dto);
    }

    return vo;
}
