#pragma once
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
#ifndef _FILECONTROLLER_H_
#define _FILECONTROLLER_H_

#include "ApiHelper.h"
#include "domain/dto/file_processing/FileDTO.h"
#include "domain/vo/file_processing/FileVO.h"
#include "domain/vo/BaseJsonVO.h"
#include "oatpp/web/protocol/http/outgoing/Response.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tag")

class FileController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FileController);

public:
	// Upload one file
	API_DEF_ENDPOINT_INFO_FILE_AUTH(ZH_WORDS_GETTER("file.upload.summary"), uploadFile,
		FileUploadDTO::Wrapper, FileUploadJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/file/upload", uploadFile,
		REQUEST(std::shared_ptr<IncomingRequest>, request), execUploadFile(request, authObject));

	// Query the file URL by file key
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("file.query-by-key.summary"), queryFileUrl, StringJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/file/query-by-key", queryFileUrl,
		QUERY(String, fileKey), execQueryFileUrl(fileKey));

	// Download one file by file key
	ENDPOINT_INFO(downloadFile)
	{
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("file.download.summary"));
		API_DEF_ADD_TAG(API_TAG);
		API_DEF_ADD_AUTH();
		info->addResponse<oatpp::swagger::Binary>(Status::CODE_200,
			"application/octet-stream", "file content");
	}
	ENDPOINT(API_M_GET, "/app/common/file/download", downloadFile, API_HANDLER_AUTH_PARAME,
		QUERY(String, fileKey, "fileKey", nullptr))
	{
		return execDownloadFile(fileKey, authObject);
	}

private:
	// Handle one file upload request
	FileUploadJsonVO::Wrapper execUploadFile(const std::shared_ptr<IncomingRequest>& request,
		const std::shared_ptr<CustomerAuthorizeObject>& authObject);
	// Handle one file URL query request
	StringJsonVO::Wrapper execQueryFileUrl(const String& fileKey);
	// Handle one file download request
	std::shared_ptr<oatpp::web::protocol::http::outgoing::Response> execDownloadFile(
		const String& fileKey, const std::shared_ptr<CustomerAuthorizeObject>& authObject);

	// Add an operation log entry to the syslog service
	void addOperatorLog(const PayloadDTO& payload, const std::string& content, const std::string& url,
		const std::string& method, const bool result, const std::string failReason,
		const std::string& userAgent, const std::string& clientIp);
	// Get the client IP address: proxy headers first, then the TCP peer address
	std::string getClientIp(const std::shared_ptr<IncomingRequest>& request) const;
	// Get the raw User-Agent header
	std::string getUserAgent(const std::shared_ptr<IncomingRequest>& request) const;
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_FILECONTROLLER_H_
