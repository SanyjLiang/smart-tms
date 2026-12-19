/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/19

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/

#pragma once
#ifndef _NOTICE_VO_
#define _NOTICE_VO_
#include "../../GlobalInclude.h"
#include "../../dto/notice/NoticeDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 通知公告列表（分页）JsonVO
 */
class NoticePageJsonVO : public JsonVO<NoticePageDTO::Wrapper>
{
	DTO_INIT(NoticePageJsonVO, JsonVO<NoticePageDTO::Wrapper>);
};

/**
 * 通知公告详情 JsonVO
 */
class NoticeDetailJsonVO : public JsonVO<NoticeDetailDTO::Wrapper>
{
	DTO_INIT(NoticeDetailJsonVO, JsonVO<NoticeDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_VO_
