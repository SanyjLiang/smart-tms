/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "stdafx.h"
#include "NoticeService.h"
#include "dao/notice/NoticeDAO.h"

NoticePageDTO::Wrapper NoticeService::queryNoticePage(
    const NoticeQuery::Wrapper& query)
{
    if (!query)
    {
        return nullptr;
    }

    const std::string errorMessage = query->validate();
    if (!errorMessage.empty())
    {
        return nullptr;
    }

    auto pages = NoticePageDTO::createShared();
    pages->pageIndex = query->pageIndex;
    pages->pageSize = query->pageSize;

    NoticeDAO dao;
    const auto total = dao.count(query);
    if (total == 0)
    {
        pages->total = static_cast<v_int64>(0);
        pages->calcPages();
        return pages;
    }

    pages->total = static_cast<v_int64>(total);
    pages->calcPages();

    const auto rows = dao.selectWithPage(query);
    for (const auto& row : rows)
    {
        auto dto = NoticeListDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(
            dto,
            row,
            noticeId, NoticeId,
            title, Title,
            publishTime, PublishTime
        );
        dto->noticeTypeId = row->getNoticeTypeId();
        if (row->getAuthorPtr()) dto->author = *row->getAuthorPtr();
        pages->addData(dto);
    }

    return pages;
}

NoticeDetailDTO::Wrapper NoticeService::queryNoticeDetail(
    const NoticeDetailQuery::Wrapper& query)
{
    if (!query)
    {
        return nullptr;
    }

    const std::string errorMessage = query->validate();
    if (!errorMessage.empty())
    {
        return nullptr;
    }

    NoticeDAO dao;
    const auto data = dao.selectDetailById(
        query->noticeId.getValue(0)
    );
    if (!data)
    {
        return nullptr;
    }

    auto detail = NoticeDetailDTO::createShared();
    detail->noticeId = data->getNoticeId();
    detail->title = data->getTitle();
    detail->publishTime = data->getPublishTime();
    detail->author = data->getAuthorPtr()
        ? *data->getAuthorPtr()
        : std::string{};
    detail->noticeTypeId = data->getNoticeTypeId();
    if (data->getAttachmentPtr()) detail->attachment = data->getAttachment();
    detail->contentText = data->getContentText();
    return detail;
}
