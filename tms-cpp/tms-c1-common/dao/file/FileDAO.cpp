#include "stdafx.h"
#include "FileDAO.h"
#include "FileMapper.h"

int FileDAO::insertFile(const FileDO& file)
{
    return insert(file);
}

FileDO FileDAO::selectById(long long fileId)
{
    string sql = "SELECT file_id, folder_type, file_name, file_size, file_key, file_type, "
                 "creator_id, creator_name, update_time, create_time FROM t_file WHERE file_id = ?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", long long, fileId);
    return sqlSession->executeQueryOne<FileDO>(sql, FileMapper(), params);
}

FileDO FileDAO::selectByKey(const std::string& fileKey)
{
    string sql = "SELECT file_id, folder_type, file_name, file_size, file_key, file_type, "
                 "creator_id, creator_name, update_time, create_time FROM t_file WHERE file_key = ?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, fileKey);
    return sqlSession->executeQueryOne<FileDO>(sql, FileMapper(), params);
}
