#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/12/10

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
#ifndef _DATATRACERADD_DTO_
#define _DATATRACERADD_DTO_
#include "oatpp/core/Types.hpp"
#include "oatpp/core/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class DataTracerAddDTO : public oatpp::DTO {
    DTO_INIT(DataTracerAddDTO, DTO);

    DTO_FIELD(oatpp::Int64, businessId);
    DTO_FIELD(oatpp::Int32, businessType);
    DTO_FIELD(oatpp::String, businessTypeDesc);
    DTO_FIELD(oatpp::Int32, operateType);
    DTO_FIELD(oatpp::String, operateTypeDesc);
    DTO_FIELD(oatpp::String, operateContent);
    DTO_FIELD(oatpp::Int64, operatorId);
    DTO_FIELD(oatpp::String, operatorName);
    DTO_FIELD(oatpp::Int32, operatorType);
    DTO_FIELD(oatpp::String, operatorTypeDesc);
    DTO_FIELD(oatpp::String, extraData);
};

class LeadSealSnapshotDTO : public oatpp::DTO {
    DTO_INIT(LeadSealSnapshotDTO, DTO);

    DTO_FIELD(oatpp::String, leadSealNumber);
};

class LeadSealExtraDataDTO : public oatpp::DTO {
    DTO_INIT(LeadSealExtraDataDTO, DTO);

    DTO_FIELD(oatpp::String, objectClass);
    DTO_FIELD(oatpp::Object<LeadSealSnapshotDTO>, before);
    DTO_FIELD(oatpp::Object<LeadSealSnapshotDTO>, after);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DATATRACERADD_DTO_