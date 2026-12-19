#include "stdafx.h"
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mofei
 @Date: 2026/12/11 21:05:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "FileController.h"
#include "URIUtil.h"
#include "controller/ApiDeclarativeServicesHelper.h"
#include "service/file_processing/FileService.h"
#include "oatpp/network/tcp/Connection.hpp"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

#include <cctype>
#include <stdexcept>
#include <string>

#ifdef LINUX
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#else
#include <winsock2.h>
#include <ws2tcpip.h>
#endif

namespace
{
	// Return true when the text contains a non-ASCII byte.
	bool hasNonAscii(const std::string& text)
	{
		for (const unsigned char ch : text)
		{
			if (ch >= 0x80) return true;
		}
		return false;
	}

	// Percent-encode a UTF-8 string for the filename* parameter.
	std::string percentEncode(const std::string& text)
	{
		static const char* HEX = "0123456789ABCDEF";
		std::string encoded;
		encoded.reserve(text.size() * 3);
		for (const unsigned char ch : text)
		{
			if (std::isalnum(ch) || ch == '-' || ch == '.' || ch == '_' || ch == '~')
			{
				encoded.push_back(static_cast<char>(ch));
			}
			else
			{
				encoded.push_back('%');
				encoded.push_back(HEX[(ch >> 4) & 0x0F]);
				encoded.push_back(HEX[ch & 0x0F]);
			}
		}
		return encoded;
	}

	// Build an ASCII-safe fallback name for the filename parameter.
	std::string asciiFallback(const std::string& text)
	{
		std::string safe;
		safe.reserve(text.size());
		for (const unsigned char ch : text)
		{
			if (ch < 0x20 || ch > 0x7e || ch == '"' || ch == '\\' || ch == ';')
			{
				safe.push_back('_');
			}
			else
			{
				safe.push_back(static_cast<char>(ch));
			}
		}
		return safe;
	}

	// Build the Content-Disposition header for a downloaded file.
	std::string buildContentDisposition(const std::string& fileName)
	{
		std::string safe = asciiFallback(fileName);
		if (safe.empty()) safe = "download";
		std::string header = "attachment; filename=\"" + safe + "\"";
		if (hasNonAscii(fileName))
		{
			header += "; filename*=UTF-8''" + percentEncode(fileName);
		}
		return header;
	}
}

FileUploadJsonVO::Wrapper FileController::execUploadFile(
	const std::shared_ptr<IncomingRequest>& request,
	const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
	auto result = FileUploadJsonVO::createShared();
	if (!authObject)
	{
		result->init(nullptr, RS_UNAUTHORIZED);
		return result;
	}

	const auto& payload = authObject->getPayload();
	const std::string logContent = "Upload file";
	const std::string logUrl = request->getStartingLine().path.std_str();
	const std::string logMethod = request->getStartingLine().method.std_str();
	const std::string logUserAgent = getUserAgent(request);
	const std::string logClientIp = getClientIp(request);

	auto logResult = [&](const bool success, const std::string& reason)
	{
		addOperatorLog(payload, logContent, logUrl, logMethod, success, reason, logUserAgent, logClientIp);
	};

	const auto contentType = request->getHeader("Content-Type");
	if (!contentType || contentType->find("multipart/form-data") == std::string::npos)
	{
		OATPP_LOGE("FileUpload", "content type is not multipart/form-data");
		result->init(nullptr, RS_CONTENT_TYPE_ERR);
		logResult(false, result->message.getValue(""));
		return result;
	}

	API_MULTIPART_INIT(container, reader);
	API_MULTIPART_CONFIG_MEMO(reader, "file", FileService::MAX_UPLOAD_BYTES + 1);
	API_MULTIPART_CONFIG_MEMO(reader, "folderType", 16);
	try
	{
		request->transferBody(&reader);
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("FileUpload", "multipart parse failed: %s", error.what());
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = error.what();
		logResult(false, result->message.getValue(""));
		return result;
	}

	if (container->count() != 2)
	{
		OATPP_LOGE("FileUpload", "expected one file and one folderType field");
		result->init(nullptr, RS_PARAMS_INVALID);
		logResult(false, result->message.getValue(""));
		return result;
	}

	API_MULTIPART_PARSE_FILE_FIELD(container, "file", file_data);
	API_MULTIPART_PARSE_FORM_FIELD_STR(container, "folderType", folder_type);

	if (!file_data || !folder_type || folder_type->size() != 1 ||
		folder_type->at(0) < '1' || folder_type->at(0) > '2')
	{
		OATPP_LOGE("FileUpload", "invalid file or folderType");
		result->init(nullptr, RS_PARAMS_INVALID);
		logResult(false, result->message.getValue(""));
		return result;
	}
	const int folderType = folder_type->at(0) - '0';

	try
	{
		const auto filename = partfile_data->getFilename().getValue("");
		result->success(FileService().uploadFile(file_data, filename, folderType, payload));
		logResult(true, "");
	}
	catch (const std::invalid_argument& error)
	{
		OATPP_LOGE("FileUpload", "invalid upload: %s", error.what());
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = error.what();
		logResult(false, result->message.getValue(""));
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("FileUpload", "upload failed: %s", error.what());
		result->init(nullptr, RS_SERVER_ERROR);
		result->message = error.what();
		logResult(false, result->message.getValue(""));
	}
	return result;
}

StringJsonVO::Wrapper FileController::execQueryFileUrl(const String& fileKey)
{
	auto result = StringJsonVO::createShared();
	try
	{
		// Query parameters are percent-encoded; decode before validation.
		const auto decodedKey = URIUtil::urlDecode(fileKey.getValue(""));
		return FileService().queryFileUrl(decodedKey);
	}
	catch (const std::invalid_argument& error)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = error.what();
	}
	catch (const std::runtime_error& error)
	{
		result->init(nullptr, RS_FAIL);
		result->message = error.what();
	}
	catch (const std::exception& error)
	{
		result->init(nullptr, RS_SERVER_ERROR);
		result->message = error.what();
	}
	return result;
}

std::shared_ptr<oatpp::web::protocol::http::outgoing::Response> FileController::execDownloadFile(
	const String& fileKey, const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
	if (!authObject)
	{
		return createResponse(Status::CODE_401, "Authentication required");
	}

	try
	{
		// Query parameters are percent-encoded; decode before validation.
		const auto decodedKey = URIUtil::urlDecode(fileKey.getValue(""));
		const auto download = FileService().downloadFile(decodedKey);
		if (!download.content)
		{
			return createResponse(Status::CODE_404, "File is unavailable");
		}

		auto response = createResponse(Status::CODE_200, download.content);
		response->putOrReplaceHeader("Content-Type", "application/octet-stream");
		response->putOrReplaceHeader("Content-Disposition",
			buildContentDisposition(download.filename).c_str());
		response->putOrReplaceHeader("Access-Control-Expose-Headers", "Content-Disposition");
		return response;
	}
	catch (const std::invalid_argument&)
	{
		return createResponse(Status::CODE_400, "Invalid fileKey");
	}
	catch (const FileService::StorageError& error)
	{
		OATPP_LOGE("FileDownload", "File download failed: %s", error.what());
		return createResponse(Status::CODE_502, "File storage is unavailable");
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("FileDownload", "File download failed: %s", error.what());
		return createResponse(Status::CODE_500, "Server error");
	}
}

void FileController::addOperatorLog(const PayloadDTO& payload, const std::string& content,
	const std::string& url, const std::string& method, const bool result,
	const std::string failReason, const std::string& userAgent, const std::string& clientIp)
{
	try
	{
		// Create the syslog client object
		API_CLIENT_CREATE(syslogClient, objectMapper, SyslogApiClient, "syslog");
		// Build the operation log model
		auto logDto = OperatorLogAddDTO::createShared();
		logDto->operateUserId = std::stoll(payload.getId());
		logDto->operateUserName = payload.getUsername();
		logDto->enterpriseId = payload.getEnterpriseId();
		logDto->module = "file_processing";
		logDto->content = content;
		logDto->url = url;
		logDto->method = method;
		logDto->successFlag = result ? (int32_t)1 : (int32_t)0;
		if (!failReason.empty())
			logDto->failReason = failReason;
		if (!userAgent.empty())
			logDto->userAgent = userAgent;
		if (!clientIp.empty())
			logDto->ip = clientIp;
		// Send the log entry
		auto res = syslogClient->addOperatorLog(payload.getToken(), logDto);
		if (res->getStatusCode() != 200)
		{
			OATPP_LOGE("Syslog", "addOperatorLog failed, status code: %d", res->getStatusCode());
		}
	}
	catch (const std::invalid_argument&)
	{
		OATPP_LOGE("Syslog", "User ID invalid get from payload");
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("Syslog", "addOperatorLog failed: %s", e.what());
	}
}

std::string FileController::getClientIp(const std::shared_ptr<IncomingRequest>& request) const
{
	// Prefer the client address reported by the reverse proxy, if any
	auto ip = request->getHeader("X-Real-IP");
	if (!ip) ip = request->getHeader("X-Forwarded-For");
	if (ip)
	{
		std::string forwarded = ip->c_str();
		auto comma = forwarded.find(',');
		if (comma != std::string::npos) forwarded = forwarded.substr(0, comma);
		return forwarded;
	}

	// Fall back to the TCP peer address of the current connection
	auto connection = std::dynamic_pointer_cast<oatpp::network::tcp::Connection>(request->getConnection());
	if (!connection) return "";

	sockaddr_storage address{};
#ifdef LINUX
	socklen_t addressLength = static_cast<socklen_t>(sizeof(address));
	if (getpeername(connection->getHandle(), (sockaddr*)&address, &addressLength) != 0) return "";
#else
	int addressLength = static_cast<int>(sizeof(address));
	if (getpeername((SOCKET)connection->getHandle(), (sockaddr*)&address, &addressLength) != 0) return "";
#endif

	char buffer[INET6_ADDRSTRLEN] = { 0 };
	void* source = (address.ss_family == AF_INET6)
		? (void*)&((sockaddr_in6*)&address)->sin6_addr
		: (void*)&((sockaddr_in*)&address)->sin_addr;
	if (inet_ntop(address.ss_family, source, buffer, sizeof(buffer)) == nullptr) return "";
	return buffer;
}

std::string FileController::getUserAgent(const std::shared_ptr<IncomingRequest>& request) const
{
	auto userAgentHeader = request->getHeader("User-Agent");
	if (!userAgentHeader || userAgentHeader->empty())
	{
		return "";
	}
	return *userAgentHeader;
}
