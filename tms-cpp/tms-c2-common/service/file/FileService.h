#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile,mooon
 @Date: 2026/11/24 15:40:00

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
#ifndef _FILE_SERVICE_H_
#define _FILE_SERVICE_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/file/FileDTO.h"

#include <cstddef>
#include <stdexcept>
#include <string>

class FileService
{
public:
    static constexpr std::size_t MAX_UPLOAD_BYTES = 50 * 1024 * 1024;

    FileUploadResultDTO::Wrapper uploadFile(const oatpp::String& file, const std::string& filename,
        int folderType, const PayloadDTO& payload);

    struct Download
    {
        std::string filename;
        oatpp::String content;
    };

    class StorageError : public std::runtime_error
    {
    public:
        using std::runtime_error::runtime_error;
    };

    Download downloadFile(const std::string& fileKey);

	// Query the downloadable URL of the file by its file key
	StringJsonVO::Wrapper queryFileUrl(const std::string& fileKey);
};

#endif // !_FILE_SERVICE_H_
