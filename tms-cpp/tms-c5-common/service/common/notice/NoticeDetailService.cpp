/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
 @Date: 2026/11/28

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
#include "NoticeDetailService.h"
#include "service/ServiceSupport.h"
#include "dao/common/dataselection/EmployeeDAO.h"
#include "dao/common/dataselection/DepartmentDAO.h"
#include "dao/common/notice/NoticeDAO.h"
#include "dao/common/notice/NoticeTypeDAO.h"
#include "dao/common/notice/NoticeViewRecordDAO.h"

NoticeDetailDTO::Wrapper NoticeDetailService::view(int64_t noticeId, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (noticeId <= 0 || !service_support::resolveEmployee(payload, actor)) return nullptr;
    auto employee = EmployeeDAO().queryById(actor.actorId, actor.enterpriseId);
    if (!employee) return nullptr;
    auto departmentIds = DepartmentDAO().queryDescendantIds(employee->getDepartmentId(), actor.enterpriseId);
    NoticeDAO noticeDao;
    auto notice = noticeDao.queryVisibleById(noticeId, actor.enterpriseId, actor.actorId, employee->getDepartmentId(), departmentIds);
    if (!notice) return nullptr;

    bool newUser = false;
    NoticeViewRecordDAO viewDao;
    auto session = viewDao.getSqlSession();
    viewDao.setAutoRelease(false);
    session->beginTransaction();
    try
    {
        auto current = viewDao.queryByNoticeAndEmployee(noticeId, actor.actorId);
        newUser = !current;
        const auto timestamp = service_support::now();
        if (current)
        {
            current->setPageViewCount(current->getPageViewCount() + 1);
            current->setLastIp("");
            current->setLastUserAgent("");
            current->setUpdateTime(timestamp);
            if (viewDao.updateViewRecord(*current) != 1)
                throw std::runtime_error("notice view record update failed");
        }
        else
        {
            NoticeViewRecordDO record;
            record.setNoticeId(noticeId);
            record.setEmployeeId(actor.actorId);
            record.setPageViewCount(1);
            record.setFirstIp("");
            record.setFirstUserAgent("");
            record.setLastIp("");
            record.setLastUserAgent("");
            record.setCreateTime(timestamp);
            record.setUpdateTime(timestamp);
            if (viewDao.insertViewRecord(record) != 1)
                throw std::runtime_error("notice view record insert failed");
        }
        NoticeDAO txNoticeDao;
        txNoticeDao.setSqlSession(session);
        txNoticeDao.setAutoRelease(false);
        if (txNoticeDao.incrementViewCount(noticeId, newUser) != 1)
            throw std::runtime_error("notice view count update failed");
        session->commitTransaction();
    }
    catch (...)
    {
        session->rollbackTransaction();
        delete session;
        return nullptr;
    }
    delete session;

    auto type = NoticeTypeDAO().queryById(notice->getNoticeTypeId());
    auto dto = NoticeDetailDTO::createShared();
    dto->noticeId = notice->getNoticeId();
    dto->title = notice->getTitle();
    dto->noticeTypeId = notice->getNoticeTypeId();
    dto->noticeTypeName = type ? type->getNoticeTypeName() : "";
    dto->allVisibleFlag = notice->getAllVisibleFlag();
    dto->scheduledPublishFlag = notice->getScheduledPublishFlag();
    dto->contentText = notice->getContentText();
    dto->contentHtml = notice->getContentHtml();
    dto->attachment = notice->getAttachment();
    dto->publishTime = notice->getPublishTime();
    dto->author = notice->getAuthor();
    dto->source = notice->getSource();
    dto->documentNumber = notice->getDocumentNumber();
    dto->pageViewCount = notice->getPageViewCount() + 1;
    dto->userViewCount = notice->getUserViewCount() + (newUser ? 1 : 0);
    dto->noticePushType = notice->getNoticePushType();
    dto->createUserName = notice->getAuthor();
    dto->createTime = notice->getCreateTime();
    dto->updateTime = notice->getUpdateTime();
    return dto;
}