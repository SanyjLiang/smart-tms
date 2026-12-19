#pragma once

#ifndef _FILEDOWNLOAD_DAO_
#define _FILEDOWNLOAD_DAO_
#include "BaseDAO.h"

#include "../../domain/do/freedom/FileDownloadDO.h"

/**
 * 下载文件数据访问对象
 */
class FileDownloadDAO : public BaseDAO
{
public:
	/**
	 * 根据文件key查询文件信息
	 *
	 * @param fileKey 文件key
	 * @return 文件信息；不存在返回空指针
	 */
	PtrFileDownloadDO selectByFileKey(const std::string& fileKey);
};

#endif // !_FILEDOWNLOAD_DAO_
