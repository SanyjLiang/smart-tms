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
#include "FileController.h"
#include "service/common/file/FileService.h"

StringJsonVO::Wrapper FileController::executeGetFileUrl(const String& fileKey)
{
    auto response = StringJsonVO::createShared();
    if (!fileKey || fileKey->find_first_not_of(" \t\r\n") == std::string::npos || fileKey->size() > 200 || fileKey->find_first_of("\r\n") != std::string::npos)
    {
        response->init("invalid fileKey.", RS_PARAMS_INVALID);
        return response;
    }
    const auto url = FileService().buildUrl(fileKey);
    if (url.empty()) { response->fail(nullptr); return response; }
    response->success(url);
    return response;
}
