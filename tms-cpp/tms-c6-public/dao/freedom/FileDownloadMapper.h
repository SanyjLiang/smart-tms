#pragma once

#ifndef _FILEDOWNLOAD_MAPPER_
#define _FILEDOWNLOAD_MAPPER_

#include "BaseDAO.h"
#include "../../domain/do/freedom/FileDownloadDO.h"

/**
 * 文件表字段映射
 *
 * SELECT 字段顺序：
 * 1 file_id
 * 2 file_name
 * 3 file_key
 * 4 file_type
 * 5 file_size
 */
class FileDownloadMapper : public Mapper<PtrFileDownloadDO>
{
public:
	PtrFileDownloadDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FileDownloadDO>();

		data->setFile_id(resultSet->getString(1));
		data->setFile_name(resultSet->getString(2));
		data->setFile_key(resultSet->getString(3));
		data->setFile_type(resultSet->getString(4));
		data->setFile_size(resultSet->getInt(5));

		return data;
	}
};

#endif // !_FILEDOWNLOAD_MAPPER_
