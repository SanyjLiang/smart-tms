#pragma once

#ifndef _FILE_DOWNLOAD_CONTROLLER_H_
#define _FILE_DOWNLOAD_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "ApiHelper.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("file.tag")
/**
 * File download interface
 */
class FileDownloadController : public oatpp::web::server::api::ApiController
{
	// Access entry of the controller
	API_ACCESS_DECLARE(FileDownloadController);
public:

	// Download a file by its key
	// The endpoint is authenticated, so the endpoint info must use the _AUTH macro too
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("file.download.summary"), downloadFile, Void, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.fileKey"), "", true);
	);
	// The _AUTH variant parses and verifies the JWT, a bare header is not enough
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/file/download", downloadFile, QUERY(String, fileKey),
		(void)authObject;
		return execFileDownload(fileKey););


private:
	// Decode the key and stream the stored file back
	std::shared_ptr<OutgoingResponse> execFileDownload(const String& fileKey);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FILE_DOWNLOAD_CONTROLLER_H_
