#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/19 23:57:04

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

#include OATPP_CODEGEN_BEGIN(DTO)

class VehicleRemoveDTO : public oatpp::DTO
{
    DTO_INIT(VehicleRemoveDTO, DTO);

    API_DTO_FIELD_REQUIRE(List<Int64>, vehicleIdList, ZH_WORDS_GETTER("vehicle.field.vehicleIdList"), true);
};

class VehicleAuditDTO : public oatpp::DTO
{
    DTO_INIT(VehicleAuditDTO, DTO);

    API_DTO_FIELD_REQUIRE(List<Int64>, vehicleIdList, ZH_WORDS_GETTER("vehicle.field.vehicleIdList"), true);
    API_DTO_FIELD_REQUIRE(Int32, auditStatus, ZH_WORDS_GETTER("vehicle.field.auditStatus"), true);
    API_DTO_FIELD(String, auditRemark, ZH_WORDS_GETTER("vehicle.field.auditRemark"), false, "");
};

#include OATPP_CODEGEN_END(DTO)
