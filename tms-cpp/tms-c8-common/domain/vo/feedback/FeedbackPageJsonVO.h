#pragma once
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
#ifndef _FEEDBACK_PAGE_JSON_VO_H_
#define _FEEDBACK_PAGE_JSON_VO_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/feedback/FeedbackPageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackPageJsonVO : public JsonVO<FeedbackPageDTO::Wrapper>
{
    DTO_INIT(FeedbackPageJsonVO, JsonVO<FeedbackPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FEEDBACK_PAGE_JSON_VO_H_
