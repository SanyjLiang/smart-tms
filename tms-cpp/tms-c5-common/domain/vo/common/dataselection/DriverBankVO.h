#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: serendipity
 @Date: 2026/11/20 22:20:00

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
#ifndef _DRIVER_BANK_VO_
#define _DRIVER_BANK_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/DriverBankDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverBankJsonVO : public JsonVO<oatpp::List<DriverBankDTO::Wrapper>> {
    DTO_INIT(DriverBankJsonVO, JsonVO<oatpp::List<DriverBankDTO::Wrapper>>);
public:
    // Empty list only. Test rows are added by the controller, not here.
    DriverBankJsonVO() {
        this->data = {};
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_BANK_VO_
