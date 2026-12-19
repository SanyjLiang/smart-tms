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
#include "FileDownloadService.h"
#include "FastDfsClient.h"
#include "dao/common/file/FileDAO.h"
#include "NacosClient.h"

// NacosString.h defines an `isNull` macro, it conflicts with sql::ResultSet::isNull on gcc
#undef isNull

std::string FileDownloadService::buildDownloadUrl(const oatpp::String& fileKey)
{
    if (!fileKey)
        return "";
    auto file = FileDAO().queryByFileKey(fileKey.getValue({}));
    if (!file) return "";
    ZO_CREATE_DFS_CLIENT_URL(dfsClient, urlPrefix);
    return urlPrefix + file->getFileKey();
}

std::string FileDownloadService::findFileName(const oatpp::String& fileKey)
{
    if (!fileKey)
        return "";
    auto file = FileDAO().queryByFileKey(fileKey.getValue({}));
    return file ? file->getFileName() : "";
}
