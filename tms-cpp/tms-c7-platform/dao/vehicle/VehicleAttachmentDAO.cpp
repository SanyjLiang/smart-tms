#include "stdafx.h"
#include "VehicleAttachmentDAO.h"

#include <string>

bool VehicleAttachmentDAO::existsFile(int64_t fileId)
{
    // 0 表示清空附件，不应进入数据库查询。
    if (fileId <= 0)
    {
        return false;
    }

    // t_file 没有软删除列，因此只按主键判断文件元数据是否存在。
    const std::string sql =
        "SELECT COUNT(*) FROM t_file WHERE file_id = ?";

    SqlParams params;
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(fileId)));

    // 公共 SqlSession 会在查询异常时返回 0，本阶段无法区分“不存在”和“查询失败”。
    // Service 会把 false 统一处理为附件不可用，避免把未确认存在的附件写入车辆。
    return getSqlSession()->executeQueryNumerical(sql, params) > 0;
}
