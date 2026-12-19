#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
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
#ifndef _FILE_UPLOAD_CONTROLLER_
#define _FILE_UPLOAD_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/file/FileUploadDTO.h"
#include "domain/vo/common/file/FileUploadVO.h"
#include "domain/dto/PayloadDTO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tag")

/**
 * Controller of the upload interface.
 *
 * The body is read as multipart/form-data: the binary part is named
 * "file", the folder is the "folderType" form field (1 or 2). Every uploaded
 * file is written to t_file by the service, then the full result is returned.
 */
class FileUploadController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FileUploadController);
public:
	// Upload one file
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.upload.summary"), uploadFile, FileUploadJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_FILE_FORM(FileUploadDTO::Wrapper);
		info->description = ZH_WORDS_GETTER("file.upload.description");
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/file/upload", uploadFile,
		REQUEST(std::shared_ptr<IncomingRequest>, request), execUploadFile(request, authObject->getPayload()));

private:
	FileUploadJsonVO::Wrapper execUploadFile(std::shared_ptr<IncomingRequest> request, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_FILE_UPLOAD_CONTROLLER_
