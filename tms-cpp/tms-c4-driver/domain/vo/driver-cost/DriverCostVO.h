#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/26 10:00:00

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
#ifndef _DRIVERCOST_VO_
#define _DRIVERCOST_VO_

#include "../../GlobalInclude.h"
#include "../../dto/driver-cost/DriverCostDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Response wrapper of one unified driver cost detail.
class DriverCostJsonVO : public JsonVO<DriverCostDetailDTO::Wrapper>
{
    DTO_INIT(DriverCostJsonVO, JsonVO<DriverCostDetailDTO::Wrapper>);
};

// Response wrapper of one page of unified driver cost records.
class DriverCostPageJsonVO : public JsonVO<DriverCostPageDTO::Wrapper>
{
    DTO_INIT(DriverCostPageJsonVO, JsonVO<DriverCostPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVERCOST_VO_
