#include "stdafx.h"
#include "dao/data_selection/AreaDAO.h"
#include "domain/do/data_selection/AreaMapper.h"

std::list<PtrAreaDO> AreaDAO::selectByParentCode(const AreaQuery::Wrapper& query)
{
    string sql =
        "SELECT a.area_code, a.parent_code, a.area_name, "
        "(SELECT COUNT(*) FROM t_area c WHERE c.parent_code = a.area_code) AS sub_count "
        "FROM t_area a WHERE a.parent_code = ? ";

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, query->parentCode.getValue(""));

    string areaName = query->areaName.getValue("");
    if (!areaName.empty())
    {
        sql += "AND a.area_name LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, areaName);
    }

    sql += "ORDER BY a.area_code";

    return sqlSession->executeQuery<PtrAreaDO>(sql, AreaMapper(), params);
}
