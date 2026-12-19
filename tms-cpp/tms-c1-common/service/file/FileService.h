#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: azhe
 @Date: 2026/11/29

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
#ifndef _FILESERVICE_H_
#define _FILESERVICE_H_
#include "../../domain/dto/FileDTO.h"

#include <string>

class FileService {
public:
    // Upload a file: generate the id, store it in FastDFS, save the metadata
    FileInfoDTO::Wrapper uploadFile(const FileUploadDTO::Wrapper& upload,
                                    const std::string& fileName,
                                    long long creatorId,
                                    const std::string& creatorName);
    // Query the access url by the file key (nginx prefix + file key)
    std::string getFileUrl(const std::string& fileKey);
    // Download by the file key: fetch it from FastDFS to a local path
    std::string downloadFile(const std::string& fileKey, std::string& fileName);
};

#endif // !_FILESERVICE_H_
