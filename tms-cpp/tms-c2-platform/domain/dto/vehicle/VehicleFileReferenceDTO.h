#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/20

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

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 车辆和挂车共用上传接口返回的文件对象。
class VehicleFileReferenceDTO : public oatpp::DTO
{
    DTO_INIT(VehicleFileReferenceDTO, DTO);

    // 文件键是已上传附件的必填标识，其余字段可随上传结果一并提交。
    DTO_FIELD(String, fileKey);
    DTO_FIELD_INFO(fileKey)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.file-key");
        info->required = true;
    }

    DTO_FIELD(Int64, fileId);
    DTO_FIELD_INFO(fileId)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.file-id");
    }

    DTO_FIELD(String, fileName);
    DTO_FIELD_INFO(fileName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.file-name");
    }

    DTO_FIELD(String, fileUrl);
    DTO_FIELD_INFO(fileUrl)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.file-url");
    }

    DTO_FIELD(Int64, fileSize);
    DTO_FIELD_INFO(fileSize)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.file-size");
    }

    DTO_FIELD(String, fileType);
    DTO_FIELD_INFO(fileType)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.file-type");
    }
};

#include OATPP_CODEGEN_END(DTO)
