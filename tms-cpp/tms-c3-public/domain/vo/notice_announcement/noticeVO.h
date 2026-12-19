#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:28:20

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
#include "../../dto/notice_announcement/noticeDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 通知详情显示JsonVO
 */
class noticeJsonVO : public JsonVO<noticeDTO::Wrapper> {
	DTO_INIT(noticeJsonVO, JsonVO<noticeDTO::Wrapper>);
};

/**
 * 通知分页显示JsonVO
 */
class noticePageJsonVO : public JsonVO<noticePageDTO::Wrapper> {
	DTO_INIT(noticePageJsonVO, JsonVO<noticePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_VO_