#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/23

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

#include "domain/GlobalInclude.h"
#include "oatpp-swagger/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

// Swagger 使用该模型生成含文件选择器的 multipart 表单。
class FileUploadDTO : public oatpp::DTO
{
    DTO_INIT(FileUploadDTO, DTO);

    API_DTO_FIELD_REQUIRE(oatpp::swagger::Binary, file, ZH_WORDS_GETTER("file.field.file"), true);
    API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folder-type"), true);
};

#include OATPP_CODEGEN_END(DTO)
