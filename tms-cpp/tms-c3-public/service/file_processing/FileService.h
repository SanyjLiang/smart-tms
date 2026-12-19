#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mofei
 @Date: 2026/12/11 21:05:00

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
#ifndef _FILE_SERVICE_
#define _FILE_SERVICE_

#include <cstddef>
#include <stdexcept>
#include <string>

#include "domain/dto/PayloadDTO.h"
#include "domain/dto/file_processing/FileDTO.h"
#include "domain/vo/BaseJsonVO.h"

/**
 * Business service of the file processing module.
 */
class FileService
{
public:
    // Maximum size of one uploaded or downloaded file (50 MiB).
    static constexpr std::size_t MAX_UPLOAD_BYTES = 50 * 1024 * 1024;

    // Upload one file and persist its metadata.
    FileUploadResultDTO::Wrapper uploadFile(const oatpp::String& file, const std::string& filename,
        int folderType, const PayloadDTO& payload);

    // Binary content and metadata of one downloaded file.
    struct Download
    {
        std::string filename;
        oatpp::String content;
    };

    // File storage failure.
    class StorageError : public std::runtime_error
    {
    public:
        using std::runtime_error::runtime_error;
    };

    // Download one file selected by file key. Returns an empty Download when the file is unknown.
    Download downloadFile(const std::string& fileKey);

    // Query the downloadable URL of one file by its file key.
    StringJsonVO::Wrapper queryFileUrl(const std::string& fileKey);

private:
    // Validate the syntax of a file key.
    static void validateKey(const std::string& fileKey);
    // Return the last path segment of a file key.
    static std::string baseName(const std::string& fileKey);
};

#endif // !_FILE_SERVICE_
