#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/05/17 11:19:05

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

#include "domain/vo/BaseJsonVO.h"
#include "ApiHelper.h"
#include "domain/vo/DuckGraham/file/FileVO.h"
#include "domain/dto/DuckGraham/file/FileAddDTO.h"
#include "oatpp/web/server/api/ApiController.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("file.tag")

/**
 * File upload interface.
 * The multipart body carries exactly the file and its folderType.
 */
class FileController : public oatpp::web::server::api::ApiController
{
	// Access entry of the controller
	API_ACCESS_DECLARE(FileController);
public:
	// Upload one file
	API_DEF_ENDPOINT_INFO_FILE_AUTH(ZH_WORDS_GETTER("file.upload.summary"), uploadFile,
		FileUploadDTO::Wrapper, FileUploadJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/file/upload", uploadFile,
		REQUEST(std::shared_ptr<IncomingRequest>, request), execUploadFile(request, authObject));

private:
	// Read the multipart body and store the file
	FileUploadJsonVO::Wrapper execUploadFile(const std::shared_ptr<IncomingRequest>& request,
		const std::shared_ptr<CustomerAuthorizeObject>& authObject);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FILECONTROLLER_H_
