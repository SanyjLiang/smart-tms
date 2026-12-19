#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: azhe
 @Date: 2026/11/25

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
#ifndef _FILE_CONTROLLER_
#define _FILE_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/FileDTO.h"
#include "domain/vo/FileVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tag")

class FileController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FileController);
public:
	// Upload a file (login required)
	API_DEF_ENDPOINT_INFO_FILE_AUTH(ZH_WORDS_GETTER("file.upload.summary"), uploadFile,
		FileUploadDTO::Wrapper, FileInfoJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/file/upload", uploadFile,
		REQUEST(std::shared_ptr<IncomingRequest>, request),
		execUploadFile(request, authObject->getPayload()));

	// Query the file url by the file key (login required)
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.url.summary"), getFileUrl,
		StringJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.fileKey"),
			"group1/M00/00/00/test-dict.xlsx", true););
	ENDPOINT(API_M_GET, "/app/common/file/query-by-key", getFileUrl,
		QUERY(String, fileKey), REQUEST(std::shared_ptr<IncomingRequest>, request),
		API_HANDLER_AUTH_PARAME)
	{
		API_HANDLER_RESP_VO(execGetFileUrl(fileKey, request, authObject->getPayload()));
	}

	// Download a file by the file key (login required)
	ENDPOINT_INFO(downloadFile)
	{
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("file.download.summary"));
		API_DEF_ADD_TAG(API_TAG);
		API_DEF_ADD_AUTH();
		API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.fileKey"), "", true);
		info->addResponse<oatpp::swagger::Binary>(Status::CODE_200, "application/octet-stream");
	}
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/file/download", downloadFile,
		QUERY(String, fileKey),
		return execDownloadFile(fileKey, authObject->getPayload()););
private:
	FileInfoJsonVO::Wrapper execUploadFile(
		const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
		const PayloadDTO& payload);
	StringJsonVO::Wrapper execGetFileUrl(const String& fileKey,
		const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
		const PayloadDTO& payload);
	std::shared_ptr<oatpp::web::protocol::http::outgoing::Response> execDownloadFile(
		const String& fileKey, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_FILE_CONTROLLER_
