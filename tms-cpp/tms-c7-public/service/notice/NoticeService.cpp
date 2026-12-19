/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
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
#include "DbInit.h"
#include "dao/notice/NoticeDAO.h"
#include <limits>
#include <stdexcept>

namespace {

void requireNoticeDatabase()
{
    if (!DbInit::getConnPool())
    {
        throw std::runtime_error("Notice database pool is not initialized.");
    }
}

void fillNoticeSummary(NoticeListItemDTO& dto, const NoticeDO& notice)
{
    dto.noticeId = static_cast<v_uint64>(notice.getNoticeId());
    dto.title = notice.getTitle();
    dto.noticeTypeId = static_cast<v_uint64>(notice.getNoticeTypeId());

    // MySQL DATETIME stores the local publication time without an offset.
    auto publishTime = notice.getPublishTime();
    if (publishTime.size() != 19)
    {
        throw std::runtime_error("Invalid notice publication time in the database.");
    }
    publishTime[10] = 'T';
    dto.publishTime = publishTime + "+08:00";
    if (const auto author = notice.getAuthorPtr())
    {
        dto.author = *author;
    }
}

} // namespace

NoticePageDTO::Wrapper NoticeService::queryAllNotices(
    std::int64_t enterpriseId, const NoticeListQuery& query, std::int64_t employeeId) const
{
    requireNoticeDatabase();
    const v_uint64 pageIndex = query.pageIndex.getValue(1);
    const v_uint64 pageSize = query.pageSize.getValue(10);
    if (pageIndex == 0 || pageSize == 0 ||
        pageIndex - 1 > (std::numeric_limits<std::uint64_t>::max)() / pageSize)
    {
        throw std::invalid_argument("Invalid notice pagination");
    }

    const std::int32_t pushType = query.noticePushType.getValue(0);
    const std::string title = query.title ? query.title.getValue("") : "";
    const std::uint64_t noticeTypeId = query.noticeTypeId ? query.noticeTypeId.getValue(0) : 0ULL;

    NoticeDAO dao;
    const auto total = dao.countVisibleList(enterpriseId, pushType, employeeId, title, noticeTypeId);
    auto page = NoticePageDTO::createShared();
    page->pageIndex = pageIndex;
    page->pageSize = pageSize;
    page->total = static_cast<v_int64>(total);
    page->calcPages();
    page->rows = oatpp::List<NoticeListItemDTO::Wrapper>::createShared();

    const std::uint64_t offset = (pageIndex - 1) * pageSize;
    if (offset >= total)
    {
        return page;
    }

    for (const auto& notice : dao.selectVisibleList(
             enterpriseId, pushType, employeeId, title, noticeTypeId, pageSize, offset))
    {
        auto item = NoticeListItemDTO::createShared();
        fillNoticeSummary(*item.get(), *notice);
        page->addData(item);
    }
    return page;
}

NoticeDetailDTO::Wrapper NoticeService::queryNoticeDetail(
    std::int64_t enterpriseId, std::int32_t pushType, std::int64_t employeeId, std::int64_t noticeId) const
{
    requireNoticeDatabase();
    const auto notice = NoticeDAO().selectVisibleById(enterpriseId, pushType, employeeId, noticeId);
    if (!notice)
    {
        return nullptr;
    }

    auto detail = NoticeDetailDTO::createShared();
    fillNoticeSummary(*detail.get(), *notice);
    detail->contentText = notice->getContentText();
    if (const auto attachment = notice->getAttachmentPtr())
    {
        detail->attachment = *attachment;
    }
    return detail;
}
