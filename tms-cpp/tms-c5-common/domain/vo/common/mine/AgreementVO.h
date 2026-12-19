#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lyk
 @Date: 2026/11/21 00:00:00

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
#ifndef TMS_C5_COMMON_MINE_AGREEMENT_VO_H
#define TMS_C5_COMMON_MINE_AGREEMENT_VO_H

#include "domain/dto/common/mine/AgreementDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class AgreementJsonVO : public JsonVO<AgreementDTO::Wrapper>
{
    DTO_INIT(AgreementJsonVO, JsonVO<AgreementDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !TMS_C5_COMMON_MINE_AGREEMENT_VO_H
