#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#ifndef C4_COMMON_FILE_ACCESS_CONTROLLER_H
#define C4_COMMON_FILE_ACCESS_CONTROLLER_H

#include "domain/query/file/FileKeyQuery.h"
#include "domain/vo/file/FileUrlVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tags.t1")

class FileAccessController : public oatpp::web::server::api::ApiController {
    API_ACCESS_DECLARE(FileAccessController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.query-by-file-key.summary"), getFileUrl, StringJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(FileKeyQuery);
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json"););
    ENDPOINT(API_M_GET, "/app/common/file/query-by-key", getFileUrl, API_HANDLER_AUTH_PARAME, QUERIES(QueryParams, params)) {
        return execResolveFile(params, false);
    }

    ENDPOINT_INFO(downloadFile) {
        API_DEF_ADD_TITLE(ZH_WORDS_GETTER("file.download.summary"));
        API_DEF_ADD_TAG(API_TAG);
        API_DEF_ADD_AUTH();
        API_DEF_QUERY_PARAM_BUILD(FileKeyQuery);
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
        info->addResponse<oatpp::swagger::Binary>(Status::CODE_200, "application/octet-stream");
    }
    ENDPOINT(API_M_GET, "/app/common/file/download", downloadFile, API_HANDLER_AUTH_PARAME, QUERIES(QueryParams, params)) {
        return execResolveFile(params, true);
    }
private:
    std::shared_ptr<OutgoingResponse> execResolveFile(const QueryParams& params, bool isDownload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // C4_COMMON_FILE_ACCESS_CONTROLLER_H
