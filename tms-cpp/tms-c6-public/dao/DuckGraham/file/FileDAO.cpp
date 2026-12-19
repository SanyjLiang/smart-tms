#include "stdafx.h"
#include "FileDAO.h"
#include "FileMapper.h"
PtrFileDO FileDAO::selectById(long long id)
{
	string sql = R"(SELECT
		file_id,
		folder_type,
		file_name,
		file_size,
		file_key,
		file_type,
		creator_id,
		creator_name,
		update_time,
		create_time
		FROM
		t_file
		WHERE
		file_id = ?)";
	return sqlSession->executeQueryOne<PtrFileDO>(sql, FileMapper(), "%ll", id);
}