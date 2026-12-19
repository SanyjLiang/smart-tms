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
#include "stdafx.h"
#include "URIUtil.h"
#include "FileAccessController.h"
#include "controller/QueryParameter.h"
#include "service/file/FileAccessService.h"

std::shared_ptr<FileAccessController::OutgoingResponse> FileAccessController::execResolveFile(
    const QueryParams& params, bool isDownload) {
    auto query = FileKeyQuery::createShared();
    auto error = queryParameter::read(params, "fileKey", query->fileKey);
    if (error.empty()) error = query->validate();
    if (!error.empty()) return createDtoResponse(Status::CODE_400, queryParameter::invalidResult(error));
    if (isDownload) {
        auto file = FileAccessService().download(*query->fileKey);
        OATPP_ASSERT_HTTP(file.content, Status::CODE_404, "File not found");
        auto response = createResponse(Status::CODE_200, file.content);
        response->putHeader("Content-Type", "application/octet-stream");
        response->putHeader("Content-Disposition", "attachment; filename*=UTF-8''" + URIUtil::urlEncode(file.filename));
        response->putHeader("Access-Control-Expose-Headers", "Content-Disposition");
        response->putHeader("Cache-Control", "no-store");
        return response;
    }
    auto data = FileAccessService().getFileUrl(*query->fileKey);
    OATPP_ASSERT_HTTP(data, Status::CODE_404, "File not found");
    auto result = StringJsonVO::createShared();
    result->success(data->url);
    auto response = createDtoResponse(Status::CODE_200, result);
    response->putHeader("Cache-Control", "no-store");
    return response;
}
