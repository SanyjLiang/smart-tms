#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "../../domain/query/notice/NoticeQuery.h"
#include "../../domain/dto/notice/NoticeDTO.h"
#include "domain/dto/PayloadDTO.h"
#include <string>

class NoticeService
{
public:
    // Notice list: current enterprise + visibility rules.
    NoticePageDTO::Wrapper listNotices(const NoticeQuery::Wrapper& query, const PayloadDTO& payload);

    // Notice detail; returns nullptr when the notice does not exist.
    // Successful reads still write t_notice_view_record and bump pv/uv (kept from
    // the previous implementation; those counters are no longer exposed by the API).
    NoticeDetailDTO::Wrapper getNoticeDetail(const oatpp::UInt64& noticeId, const PayloadDTO& payload,
        const std::string& ip, const std::string& userAgent);
};
