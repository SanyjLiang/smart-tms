#include "stdafx.h"
#include "DataSelectDAO.h"
#include "CarCostCategoryMapper.h"
#include "dao/hermir/ReadQuery.h"

std::list<CarCostCategoryDO> DataSelectDAO::selectCostCategories(const DataSelectQuery::Wrapper& query)
{
    // Explicit column list, no SELECT *
    std::string sql = "SELECT category_id, cost_type, category_name, pay_mode, sort "
        "FROM t_car_cost_category "
        "WHERE deleted_flag = 0";
    SqlParams params;
    if (query)
    {
        const std::string keywords = query->keywords.getValue("");
        if (!keywords.empty())
        {
            sql += " AND category_name LIKE ? ESCAPE '!'";
            SQLPARAMS_PUSH(params, "s", std::string, hermir::buildNamePattern(keywords));
        }

        const int32_t costType = query->costType.getValue(0);
        if (costType > 0)
        {
            sql += " AND cost_type = ?";
            SQLPARAMS_PUSH(params, "i", int32_t, costType);
        }

        const int32_t payMode = query->payMode.getValue(0);
        if (payMode > 0)
        {
            sql += " AND pay_mode = ?";
            SQLPARAMS_PUSH(params, "i", int32_t, payMode);
        }
    }
    sql += " ORDER BY sort ASC, category_id ASC";

    hermir::ReadQuery result(sqlSession, sql, params);
    std::list<CarCostCategoryDO> rows;
    while (result.get()->next())
    {
        rows.push_back(CarCostCategoryMapper().mapper(result.get()));
    }
    return rows;
}
