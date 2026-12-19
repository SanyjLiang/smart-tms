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
#include "stdafx.h"
#include "FileDownloadController.h"
#include "service/common/file/FileDownloadService.h"

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> FileDownloadController::executeDownload(const String& fileKey)
{
    if (!fileKey || fileKey->find_first_not_of(" \t\r\n") == std::string::npos || fileKey->size() > 200 || fileKey->find_first_of("\r\n") != std::string::npos)
        return createResponse(Status::CODE_400, "invalid fileKey");
    FileDownloadService service;
    const auto location = service.buildDownloadUrl(fileKey);
    if (location.empty()) return createResponse(Status::CODE_404, "file not found");
    auto response = createResponse(Status::CODE_302, "");
    response->putHeader("Location", location);
    const auto fileName = service.findFileName(fileKey);
    if (!fileName.empty())
        response->putHeader("Content-Disposition", "attachment; filename=\"" + fileName + "\"");
    return response;
}
