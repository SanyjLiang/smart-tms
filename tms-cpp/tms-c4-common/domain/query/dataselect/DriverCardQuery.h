/*
 Copyright Zero One Star. All rights reserved.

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

#pragma once

#include <charconv>
#include <cstdint>
#include <string>
#include <system_error>

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 司机油卡列表和银行卡列表共用的查询参数。
class DriverCardQuery : public oatpp::DTO
{
    DTO_INIT(DriverCardQuery, oatpp::DTO);

    DTO_FIELD(oatpp::UInt64, driverId);
    DTO_FIELD_INFO(driverId) { info->required = true; }
};

class DriverOilCardQuery : public DriverCardQuery
{
    DTO_INIT(DriverOilCardQuery, DriverCardQuery);
    DTO_FIELD(oatpp::UInt64, enterpriseId);
};

#include OATPP_CODEGEN_END(DTO)
