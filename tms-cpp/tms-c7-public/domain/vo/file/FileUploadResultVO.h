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
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 文件引用可作为车辆和挂车表单中的附件对象。
class FileUploadResultVO : public oatpp::DTO
{
    DTO_INIT(FileUploadResultVO, DTO);

    API_DTO_FIELD_DEFAULT(UInt64, fileId, ZH_WORDS_GETTER("file.field.file-id"));
    API_DTO_FIELD_DEFAULT(String, fileKey, ZH_WORDS_GETTER("file.field.file-key"));
    API_DTO_FIELD_DEFAULT(String, fileName, ZH_WORDS_GETTER("file.field.file-name"));
    API_DTO_FIELD_DEFAULT(Int32, fileSize, ZH_WORDS_GETTER("file.field.file-size"));
    API_DTO_FIELD_DEFAULT(String, fileType, ZH_WORDS_GETTER("file.field.file-type"));
    API_DTO_FIELD_DEFAULT(Int32, folderType, ZH_WORDS_GETTER("file.field.folder-type"));
};

class FileUploadResultJsonVO : public JsonVO<FileUploadResultVO::Wrapper>
{
    DTO_INIT(FileUploadResultJsonVO, JsonVO<FileUploadResultVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
