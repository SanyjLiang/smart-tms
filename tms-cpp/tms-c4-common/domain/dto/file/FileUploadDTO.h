#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouhongyu
 @Date: 2026/11/27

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
#ifndef C4_COMMON_FILE_UPLOAD_DTO_H
#define C4_COMMON_FILE_UPLOAD_DTO_H

#include "../../GlobalInclude.h"
#include <charconv>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

class FileUploadDTO : public oatpp::DTO
{
    DTO_INIT(FileUploadDTO, DTO);

    // Uploaded binary file.
    API_DTO_FIELD_REQUIRE(oatpp::swagger::Binary, file, ZH_WORDS_GETTER("file.field.file"), true);

    // 1: common file, 2: owner-related file.
    API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"), true);

public:
    static std::string validateMultipart(
        const oatpp::String& fileContent,
        const oatpp::String& rawFolderType)
    {
        if (!fileContent || fileContent->size() == 0)
            return "file is required.";

        if (!rawFolderType || rawFolderType->empty())
            return "folderType is required.";

        const std::string value = rawFolderType.getValue("");
        int folderType = 0;
        const auto result = std::from_chars(
            value.data(),
            value.data() + value.size(),
            folderType
        );

        if (result.ec != std::errc() ||
            result.ptr != value.data() + value.size() ||
            (folderType != 1 && folderType != 2))
        {
            return "folderType must be 1 or 2.";
        }

        return "";
    }

    std::string validate() const
    {
        if (!file)
            return "file is required.";

        if (!folderType || (*folderType != 1 && *folderType != 2))
            return "folderType must be 1 or 2.";

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // C4_COMMON_FILE_UPLOAD_DTO_H
