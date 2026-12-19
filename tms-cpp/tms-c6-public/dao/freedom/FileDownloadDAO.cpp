#include "stdafx.h"
#include "FileDownloadDAO.h"
#include "FileDownloadMapper.h"

PtrFileDownloadDO FileDownloadDAO::selectByFileKey(
	const std::string& fileKey)
{
	const std::string sql =
		"SELECT file_id, file_name, file_key, file_type, file_size "
		"FROM t_file "
		"WHERE file_key = ?";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, fileKey);

	return sqlSession->executeQueryOne<PtrFileDownloadDO>(
		sql,
		FileDownloadMapper(),
		params
	);
}
