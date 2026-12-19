#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 0:27:04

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

#include "domain/dto/file/fileDTO.h"
#include "domain/dto/file/FileUploadDTO.h"
#include "domain/vo/file/fileVO.h"

// API controller code generation.
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("file.tags.t1")

class FileController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FileController);
public:
	// Define the file upload endpoint description.
	API_DEF_ENDPOINT_INFO_FILE_AUTH(
		ZH_WORDS_GETTER("file.upload.summary"),
		UploadFile,
		FileUploadDTO::Wrapper,
		FileJsonVO::Wrapper,
		API_TAG
	);
	// Bind the file upload endpoint.
	API_HANDLER_ENDPOINT_AUTH(
		API_M_POST,
		"/app/common/file/upload",
		UploadFile,
		REQUEST(std::shared_ptr<IncomingRequest>, request),
		executeUploadFile(request, authObject->getPayload())
	);
private:
	// Execute the file upload request.
	FileJsonVO::Wrapper executeUploadFile(
		const std::shared_ptr<IncomingRequest>& request,
		const PayloadDTO& payload
	);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif // _FILECONTROLLER_H_
