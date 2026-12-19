#include "stdafx.h"
#include "FileService.h"
#include "dao/Celine/file/FileDAO.h"
#include "service/freedom/FileStorageConfig.h"

#include <stdexcept>
#include <string>

StringJsonVO::Wrapper CelineFileService::queryFileUrl(const std::string& fileKey)
{
	// 1. The key is required
	if (fileKey.empty())
	{
		throw std::invalid_argument("fileKey is required");
	}

	// 2. The key must be registered before a url is handed out
	CelineFileDAO dao;
	const auto file = dao.selectByFileKey(fileKey);
	if (!file)
	{
		throw std::runtime_error("file not found");
	}

	// 3. Public url points to the FastDFS nginx server
	auto vo = StringJsonVO::createShared();
	vo->success("http://" + resolveFastDfsNginxServer() + "/" + file->getFileKey());
	return vo;
}
