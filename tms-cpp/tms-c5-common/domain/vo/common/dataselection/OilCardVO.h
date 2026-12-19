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
#ifndef _OIL_CARD_VO_
#define _OIL_CARD_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/OilCardDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class OilCardJsonVO : public JsonVO<oatpp::List<OilCardDTO::Wrapper>> {
    DTO_INIT(OilCardJsonVO, JsonVO<oatpp::List<OilCardDTO::Wrapper>>);
public:
    // Empty list only. Test rows are added by the controller, not here.
    OilCardJsonVO() {
        this->data = {};
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OIL_CARD_VO_
