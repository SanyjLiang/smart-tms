#include "stdafx.h"
#include "FileDownloadController.h"
#include "../../service/freedom/FileDownloadService.h"

#include "URIUtil.h"
#include "oatpp/web/protocol/http/outgoing/BufferBody.hpp"

#include <cctype>
#include <stdexcept>
#include <string>

namespace
{
	// Reject malformed percent escapes before decoding the key
	std::string decodeFileKey(const std::string& encoded)
	{
		for (auto position = encoded.find('%'); position != std::string::npos;
			position = encoded.find('%', position + 3)) {
			if (encoded.size() - position < 3 ||
				!std::isxdigit(static_cast<unsigned char>(encoded[position + 1])) ||
				!std::isxdigit(static_cast<unsigned char>(encoded[position + 2]))) {
				throw std::invalid_argument("Invalid fileKey encoding");
			}
		}
		return URIUtil::urlDecode(encoded);
	}
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse>
FileDownloadController::execFileDownload(const String& fileKey)
{
	try
	{
		const std::string key = decodeFileKey(fileKey ? fileKey->c_str() : std::string());
		auto result = FileDownloadService().download(key);
		if (!result)
		{
			return createResponse(Status::CODE_404, "File is unavailable");
		}

		// File content is binary, build the body by size so a zero byte cannot cut it
		using oatpp::web::protocol::http::outgoing::BufferBody;
		auto response = OutgoingResponse::createShared(
			Status::CODE_200,
			BufferBody::createShared(
				String(result->content.data(), static_cast<v_buff_size>(result->content.size())),
				"application/octet-stream")
		);
		response->putHeader("Content-Disposition",
			"attachment; filename=\"download\"; filename*=UTF-8''" + URIUtil::urlEncode(result->fileName));
		response->putHeader("Access-Control-Expose-Headers", "Content-Disposition");
		return response;
	}
	catch (const std::invalid_argument&)
	{
		return createResponse(Status::CODE_400, "Invalid fileKey");
	}
	catch (const FileDownloadService::StorageError& error)
	{
		OATPP_LOGE("FileDownloadController", "File download failed: %s", error.what());
		return createResponse(Status::CODE_502, "File storage is unavailable");
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("FileDownloadController", "File download failed: %s", error.what());
		return createResponse(Status::CODE_500, "Server error");
	}
}
