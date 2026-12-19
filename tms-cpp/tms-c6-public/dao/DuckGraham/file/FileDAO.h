#pragma once
#ifndef _FILEDAO_H_
#define _FILEDAO_H_
#include "BaseDAO.h"
#include "../../../domain/do/freedom/FileDownloadDO.h"
#include "../../../domain/dto/DuckGraham/file/FileAddDTO.h"

/**
 * File data access object
 */
class FileDAO : public BaseDAO
{
public:
	// Query one record by primary key file_id
	PtrFileDO selectById(long long id);
};

#endif // !_FILEDAO_H_