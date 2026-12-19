#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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

#include "domain/vo/file/FileVO.h"
#include "domain/vo/BaseJsonVO.h"
#include "ApiHelper.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tag")

class FileController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FileController);
public:
	// Define the file upload interface
    API_DEF_ENDPOINT_INFO_FILE_AUTH(ZH_WORDS_GETTER("file.upload.summary"), uploadFile,
        FileUploadDTO::Wrapper, FileUploadJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/file/upload", uploadFile,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execUploadFile(request, authObject));
    // Endpoint info: query file URL by file key
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.query-by-key.summary"), queryFileUrl, StringJsonVO::Wrapper,
                               API_TAG,
                               auto& fileKey = info->queryParams["fileKey"];
                               fileKey.description = ZH_WORDS_GETTER("file.field.fileKey");
                               fileKey.addExample("default", String("group1/M00/00/00/test-dict.xlsx"));
                               fileKey.required = true;);
    // Endpoint binding
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/file/query-by-key", queryFileUrl, QUERY(String, fileKey),
                              execQueryFileUrl(fileKey));
    // Define the file download interface
    ENDPOINT_INFO(downloadFile)
    {
        API_DEF_ADD_TITLE(ZH_WORDS_GETTER("file.download.summary"));
        API_DEF_ADD_TAG(API_TAG);
        API_DEF_ADD_AUTH();
        auto& fileKey = info->queryParams["fileKey"];
        fileKey.description = ZH_WORDS_GETTER("file.field.fileKey");
        fileKey.addExample("default", String(""));
        fileKey.required = true;
        info->addResponse<oatpp::swagger::Binary>(Status::CODE_200, "application/octet-stream");
    }
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/file/download", downloadFile, QUERY(String, fileKey),
                                     return execDownloadFile(fileKey, authObject););

private:
	// Resolve the file URL by key.
    StringJsonVO::Wrapper execQueryFileUrl(const String &fileKey);

    FileUploadJsonVO::Wrapper execUploadFile(const std::shared_ptr<IncomingRequest>& request,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
    std::shared_ptr<OutgoingResponse> execDownloadFile(const String &fileKey,
                                                       const std::shared_ptr<CustomerAuthorizeObject> &authObject);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FILE_CONTROLLER_
