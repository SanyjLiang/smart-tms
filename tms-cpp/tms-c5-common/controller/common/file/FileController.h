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
#ifndef _FILE_CONTROLLER_H_
#define _FILE_CONTROLLER_H_
#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("file.tag")
class FileController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FileController);
public:
	// Get the access URL of a file by file key
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.url.summary"),
		getFileUrl, StringJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.fileKey"), "group1/M00/00/00/test.jpg", true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/file/query-by-key", getFileUrl,
		QUERY(String, fileKey), executeGetFileUrl(fileKey));
private:
	// Execute the file URL query
	StringJsonVO::Wrapper executeGetFileUrl(const String& fileKey);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_FILE_CONTROLLER_H_
