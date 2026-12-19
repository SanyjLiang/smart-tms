#include "stdafx.h"
#include "FileUrlController.h"
#include "service/Celine/file/FileService.h"

#include <stdexcept>
#include <string>

StringJsonVO::Wrapper FileUrlController::execQueryFileUrl(const String& fileKey)
{
	auto result = StringJsonVO::createShared();
	const std::string key = fileKey ? fileKey->c_str() : std::string();
	try
	{
		return CelineFileService().queryFileUrl(key);
	}
	catch (const std::invalid_argument& error)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = error.what();
		return result;
	}
	catch (const std::runtime_error& error)
	{
		result->init(nullptr, RS_FAIL);
		result->message = error.what();
		return result;
	}
	catch (const std::exception& error)
	{
		result->init(nullptr, RS_SERVER_ERROR);
		result->message = error.what();
		return result;
	}
}
