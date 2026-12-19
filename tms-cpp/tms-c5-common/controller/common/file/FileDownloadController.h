/*
 Copyright Zero One Star. All rights reserved.
 @Author: Fengyue
 @Date: 2026/11/28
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
#ifndef _FILE_DOWNLOAD_CONTROLLER_H_
#define _FILE_DOWNLOAD_CONTROLLER_H_
#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("file.tag")
class FileDownloadController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FileDownloadController);
public:
	// Download a file by file key and return a binary stream
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.download.summary"),
		downloadFile, oatpp::Void, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.fileKey"), "group1/M00/00/00/test.jpg", true);
	);
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/file/download", downloadFile,
		QUERY(String, fileKey), return executeDownload(fileKey););
private:
	// Execute the file download
	std::shared_ptr<OutgoingResponse> executeDownload(const String& fileKey);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_FILE_DOWNLOAD_CONTROLLER_H_
