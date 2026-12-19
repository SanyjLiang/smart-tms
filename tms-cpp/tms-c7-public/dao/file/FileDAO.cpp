#include "stdafx.h"
#include "FileDAO.h"

#include "FileMapper.h"

int FileDAO::insertFile(const FileDO& data)
{
    // 目标库的主键不是自增列，Service 必须先设置 file_id。
    return insert(data);
}

PtrFileDO FileDAO::selectFileById(int64_t fileId)
{
    // t_file 没有 deleted_flag，所以这里不能写“只查未删除文件”。
    // 查询字段必须与 FileMapper 读取的字段保持完全一致。
    const std::string sql =
        "SELECT file_id, folder_type, file_name, file_size, file_key, "
        "file_type, creator_id, creator_name, update_time, create_time "
        "FROM t_file WHERE file_id = ? LIMIT 1";

    SqlParams params;
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(fileId)));

    FileMapper mapper;
    return getSqlSession()->executeQueryOne<PtrFileDO, FileMapper>(
        sql,
        mapper,
        params);
}

PtrFileDO FileDAO::selectFileByKey(const std::string& fileKey)
{
    const std::string sql =
        "SELECT file_id, folder_type, file_name, file_size, file_key, "
        "file_type, creator_id, creator_name, update_time, create_time "
        "FROM t_file WHERE file_key = ? LIMIT 1";

    SqlParams params;
    params.emplace_back(SqlParam(
        "s",
        std::make_shared<std::string>(fileKey)));

    FileMapper mapper;
    return getSqlSession()->executeQueryOne<PtrFileDO, FileMapper>(
        sql,
        mapper,
        params);
}

bool FileDAO::existsByFileKey(const std::string& fileKey)
{
    // COUNT(*) 足够判断是否存在，不需要把整条记录查出来。
    const std::string sql =
        "SELECT COUNT(*) FROM t_file WHERE file_key = ?";

    SqlParams params;
    params.emplace_back(SqlParam(
        "s",
        std::make_shared<std::string>(fileKey)));

    return getSqlSession()->executeQueryNumerical(sql, params) > 0;
}
