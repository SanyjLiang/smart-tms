#pragma once

#ifndef _FILESERVICE_H_
#define _FILESERVICE_H_

#include <string>

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/Celine/file/FileUrlVO.h"
using namespace oatpp;

/**
 * File business layer: query the public url of a stored file.
 */
class CelineFileService
{
public:
	/**
	 * Query the downloadable url by file key.
	 *
	 * @param fileKey storage key recorded in t_file
	 * @return response carrying the url
	 * @throws std::invalid_argument when the key is empty
	 * @throws std::runtime_error when the key is not registered
	 */
	StringJsonVO::Wrapper queryFileUrl(const std::string& fileKey);
};

#endif // !_FILESERVICE_H_
