#include "stdafx.h"
#include "PicDAO.h"

#include "PicMapper.h"

#include <sstream>
#include <string>

namespace
{
    // 把已赋值的 PicDO 字段拼入 UPDATE SET。
    template <class T>
    void appendUpdateField(
        std::ostringstream& sql,
        SqlParams& params,
        bool& isFirst,
        const char* column,
        const char* sqlType,
        const std::shared_ptr<T>& value)
    {
        if (!value)
        {
            return;
        }

        if (!isFirst)
        {
            sql << ", ";
        }

        isFirst = false;
        sql << column << " = ?";

        std::shared_ptr<void> erasedValue = value;
        params.emplace_back(SqlParam(sqlType, erasedValue));
    }
}

int PicDAO::insertPic(const PicDO& data)
{
    // 目标库的主键不是自增列，Service 必须先设置 pic_id。
    return insert(data);
}

PtrPicDO PicDAO::selectPicById(
    int64_t picId,
    int64_t enterpriseId)
{
    const std::string sql =
        "SELECT pic_id, type, enterprise_id, title, remark, img_key, "
        "enable_flag, seq, start_time, end_time, update_time, create_time, "
        "create_user_id, create_user_name "
        "FROM t_pic WHERE pic_id = ? AND enterprise_id = ? LIMIT 1";

    SqlParams params;
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(picId)));
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(enterpriseId)));

    PicMapper mapper;
    return getSqlSession()->executeQueryOne<PtrPicDO, PicMapper>(
        sql,
        mapper,
        params);
}

int PicDAO::updatePic(
    const PicDO& data,
    int64_t enterpriseId)
{
    std::ostringstream sql;
    SqlParams params;
    bool isFirst = true;

    sql << "UPDATE t_pic SET ";

    // 普通字段和审计字段可以部分更新；主键和企业 ID 不放进 SET。
    appendUpdateField(
        sql, params, isFirst, "type", "i", data.getTypePtr());
    appendUpdateField(
        sql, params, isFirst, "title", "s", data.getTitlePtr());
    appendUpdateField(
        sql, params, isFirst, "remark", "s", data.getRemarkPtr());
    appendUpdateField(
        sql, params, isFirst, "img_key", "s", data.getImgKeyPtr());
    appendUpdateField(
        sql, params, isFirst, "enable_flag", "ui", data.getEnableFlagPtr());
    appendUpdateField(
        sql, params, isFirst, "seq", "ui", data.getSeqPtr());
    appendUpdateField(
        sql, params, isFirst, "start_time", "dt", data.getStartTimePtr());
    appendUpdateField(
        sql, params, isFirst, "end_time", "dt", data.getEndTimePtr());
    appendUpdateField(
        sql, params, isFirst, "update_time", "dt", data.getUpdateTimePtr());

    if (isFirst)
    {
        return 0;
    }

    sql << " WHERE pic_id = ? AND enterprise_id = ?";
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(data.getPicId())));
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(enterpriseId)));

    return getSqlSession()->executeUpdate(sql.str(), params);
}

int PicDAO::deletePic(
    int64_t picId,
    int64_t enterpriseId)
{
    // pic_id 和企业 ID 都必须匹配，避免只凭主键删除其他企业的数据。
    const std::string sql =
        "DELETE FROM t_pic WHERE pic_id = ? AND enterprise_id = ?";

    SqlParams params;
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(picId)));
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(enterpriseId)));

    return getSqlSession()->executeUpdate(sql, params);
}
