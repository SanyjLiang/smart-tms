#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:34:14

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

#ifndef _NOTICE_VO_
#define _NOTICE_VO_

#include "../../GlobalInclude.h"
#include "../../dto/notice/noticeDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticeListJsonVO
    : public JsonVO<List<NoticeListDTO::Wrapper>>
{
    DTO_INIT(
        NoticeListJsonVO,
        JsonVO<List<NoticeListDTO::Wrapper>>
    );
};

class NoticeDetailJsonVO
    : public JsonVO<NoticeDetailDTO::Wrapper>
{
    DTO_INIT(
        NoticeDetailJsonVO,
        JsonVO<NoticeDetailDTO::Wrapper>
    );
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NOTICE_VO_