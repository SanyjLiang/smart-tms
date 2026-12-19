#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/21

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

#include "../vehicle/VehicleFileReferenceDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 新增挂车的请求体，字段对应移动端表单和 t_bracket。
class TrailerAddDTO : public oatpp::DTO
{
    DTO_INIT(TrailerAddDTO, DTO);

    // 新建时必须提交速记码、经营方式和完整车牌号。
    DTO_FIELD(String, shorthandCode);
    DTO_FIELD_INFO(shorthandCode)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.shorthand-code");
        info->required = true;
    }

    DTO_FIELD(Int32, businessMode);
    DTO_FIELD_INFO(businessMode)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.business-mode");
        info->required = true;
    }

    DTO_FIELD(String, bracketNo);
    DTO_FIELD_INFO(bracketNo)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.bracket-no");
        info->required = true;
    }

    DTO_FIELD(Int64, managerId);
    DTO_FIELD_INFO(managerId)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.manager-id");
    }

    DTO_FIELD(String, owner);
    DTO_FIELD_INFO(owner)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.owner");
    }

    DTO_FIELD(String, nature);
    DTO_FIELD_INFO(nature)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.nature");
    }

    DTO_FIELD(String, vin);
    DTO_FIELD_INFO(vin)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.vin");
    }

    // 原型中的车辆类型为文本输入，对应挂车表的型号字段。
    DTO_FIELD(String, type);
    DTO_FIELD_INFO(type)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.type");
    }

    DTO_FIELD(Int32, plateColorCode);
    DTO_FIELD_INFO(plateColorCode)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.plate-color-code");
    }

    // 重量与载重分别提交，单位均为千克。
    DTO_FIELD(Float64, weight) = 0.0;
    DTO_FIELD_INFO(weight)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.weight");
    }

    DTO_FIELD(Float64, tonnage);
    DTO_FIELD_INFO(tonnage)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.tonnage");
    }

    DTO_FIELD(String, registerTime);
    DTO_FIELD_INFO(registerTime)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.register-time");
    }

    DTO_FIELD(String, issueTime);
    DTO_FIELD_INFO(issueTime)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.issue-time");
    }

    // 先上传证件，再将文件对象按正本、副本分别提交。
    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, drivingLicenseAttachment) =
        List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(drivingLicenseAttachment)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.driving-license-attachment");
    }

    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, drivingLicenseEctypeAttachment) =
        List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(drivingLicenseEctypeAttachment)
    {
        info->description = ZH_WORDS_GETTER("trailer.field.driving-license-ectype-attachment");
    }
};

#include OATPP_CODEGEN_END(DTO)
