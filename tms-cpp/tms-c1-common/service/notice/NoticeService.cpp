/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "stdafx.h"
#include "NoticeService.h"
#include "../../dao/common/EmployeeDAO.h"
#include "../../dao/notice/NoticeDAO.h"
#include "../../dao/notice/NoticeViewRecordDAO.h"
#include <stdexcept>

NoticePageDTO::Wrapper NoticeService::listNotices(const NoticeQuery::Wrapper& query, const PayloadDTO& payload)
{
    // c8: the requested push side must be the side the token belongs to.
    if (!query || !query->noticePushType ||
        query->noticePushType.getValue(0) != payload.getUserType()) {
        throw std::invalid_argument("Notice push type must match the reader");
    }

    auto pages = NoticePageDTO::createShared();

    // pageIndex min 1; pageSize min 1 (fallback 10), max 200.
    uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    if (pageIndex < 1) pageIndex = 1;
    if (pageSize < 1) pageSize = 10;
    if (pageSize > 200) pageSize = 200;

    pages->pageIndex = pageIndex;
    pages->pageSize = pageSize;
    pages->total = v_int64(0);
    pages->pages = v_int64(0);
    pages->rows = oatpp::List<NoticeListDTO::Wrapper>::createShared();

    std::string enterpriseId = EmployeeDAO().queryEnterpriseId(payload.getId());
    if (enterpriseId.empty()) return pages;

    int employeeId = 0;
    try {
        employeeId = std::stoi(payload.getId());
    } catch (...) {
        employeeId = 0;
    }
    if (employeeId <= 0) return pages;

    NoticeDAO dao;
    uint64_t total = dao.count(query, enterpriseId, employeeId);
    pages->total = static_cast<int64_t>(total);
    pages->calcPages();
    if (total == 0) return pages;

    uint64_t offset = (pageIndex - 1) * pageSize;
    for (const auto& row : dao.selectWithPage(query, enterpriseId, employeeId, offset, pageSize))
    {
        auto dto = NoticeListDTO::createShared();
        dto->noticeId = row.noticeId;
        dto->title = row.title;
        dto->noticeTypeId = row.noticeTypeId;
        dto->publishTime = row.publishTime;
        // c8 requires t_notice.author, not the old publisher field.
        dto->author = row.author;
        pages->addData(dto);
    }
    return pages;
}

NoticeDetailDTO::Wrapper NoticeService::getNoticeDetail(const oatpp::UInt64& noticeId, const PayloadDTO& payload,
    const std::string& ip, const std::string& userAgent)
{
    if (!noticeId || noticeId.getValue(0) == 0) return nullptr;

    uint64_t id = noticeId.getValue(0);
    NoticeDAO dao;
    NoticeDO notice = dao.queryById(id);
    if (!notice.getNoticeIdPtr()) return nullptr;

    auto dto = NoticeDetailDTO::createShared();
    dto->noticeId = notice.getNoticeId();
    dto->title = notice.getTitle();
    dto->noticeTypeId = notice.getNoticeTypeId();
    dto->publishTime = notice.getPublishTime();
    dto->author = notice.getAuthor();
    dto->contentText = notice.getContentText();
    // c8 contract: a single string. t_notice.attachment is already a
    // comma-separated list of file keys, so keep it as stored.
    dto->attachment = notice.getAttachment();

    int employeeId = 0;
    try {
        employeeId = std::stoi(payload.getId());
    } catch (...) {
        employeeId = 0;
    }

    if (employeeId > 0)
    {
        NoticeViewRecordDAO viewRecordDao;
        bool firstView = !viewRecordDao.exists(static_cast<int>(id), employeeId);
        if (firstView) {
            viewRecordDao.insert(static_cast<int>(id), employeeId, ip, userAgent);
            viewRecordDao.incrementNoticeUv(id);
        } else {
            viewRecordDao.update(static_cast<int>(id), employeeId, ip, userAgent);
        }
        viewRecordDao.incrementNoticePv(id);
    }

    return dto;
}
