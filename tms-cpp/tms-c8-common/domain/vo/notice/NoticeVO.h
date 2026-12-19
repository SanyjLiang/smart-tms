#pragma once

#ifndef _NOTICE_VO_
#define _NOTICE_VO_

#include "../../GlobalInclude.h"
#include "domain/dto/notice/NoticeDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticePageJsonVO : public JsonVO<NoticePageDTO::Wrapper>
{
    DTO_INIT(NoticePageJsonVO, JsonVO<NoticePageDTO::Wrapper>);
};

class NoticeDetailJsonVO : public JsonVO<NoticeDetailDTO::Wrapper>
{
    DTO_INIT(NoticeDetailJsonVO, JsonVO<NoticeDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NOTICE_VO_
