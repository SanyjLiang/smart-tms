#include "stdafx.h"
#include "DictValueDAO.h"
#include "DictValueMapper.h"
#include <string>

namespace
{
    // Escape the LIKE wildcards of the user input, '\' is the escape character
    std::string escapeLike(const std::string& text)
    {
        std::string escaped;
        escaped.reserve(text.size() + 8);
        for (const char ch : text)
        {
            if (ch == '\\' || ch == '%' || ch == '_')
            {
                escaped += '\\';
            }
            escaped += ch;
        }
        return escaped;
    }
}

std::list<DictValueDO> DictValueDAO::selectByKeyCode(const std::string& keyCode,
    const std::string& keyword)
{
    string sql =
        "SELECT v.dict_value_id, v.dict_key_id, v.value_code, v.value_name, v.remark, "
        "v.sort, v.deleted_flag, v.update_time, v.create_time "
        "FROM t_dict_key k "
        "INNER JOIN t_dict_value v ON v.dict_key_id = k.dict_key_id "
        "WHERE k.key_code = ? AND k.deleted_flag = 0 AND v.deleted_flag = 0 ";

    if (keyword.empty())
    {
        sql += "ORDER BY v.sort ASC, v.dict_value_id ASC";
        return sqlSession->executeQuery<DictValueDO>(sql, DictValueMapper(), "%s", keyCode);
    }

    sql += "AND v.value_name LIKE ? ESCAPE '\\\\' ORDER BY v.sort ASC, v.dict_value_id ASC";
    return sqlSession->executeQuery<DictValueDO>(sql, DictValueMapper(), "%s%s", keyCode,
        "%" + escapeLike(keyword) + "%");
}
