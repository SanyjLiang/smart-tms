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
#include "NoticeEmployeeService.h"
#include "service/ServiceSupport.h"
#include "dao/common/dataselection/EmployeeDAO.h"
#include "dao/common/dataselection/DepartmentDAO.h"
#include "dao/common/notice/NoticeDAO.h"

NoticePageDTO::Wrapper NoticeEmployeeService::queryPage(const NoticeEmployeeQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto page = NoticePageDTO::createShared();
    service_support::ActorContext actor;
    if (!query || !service_support::resolveEmployee(payload, actor)) return page;
    auto employee = EmployeeDAO().queryById(actor.actorId, actor.enterpriseId);
    if (!employee) return page;
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    auto departmentIds = DepartmentDAO().queryDescendantIds(employee->getDepartmentId(), actor.enterpriseId);
    NoticeDAO dao;
    page->total = dao.countForEmployee(query, actor.enterpriseId, actor.actorId, employee->getDepartmentId(), departmentIds);
    if (page->total.getValue(0) > 0)
    {
        for (auto& item : dao.selectForEmployee(query, actor.enterpriseId, actor.actorId, employee->getDepartmentId(), departmentIds))
        {
            auto dto = NoticeEmployeeDTO::createShared();
            dto->noticeId = item->getNoticeId();
            dto->title = item->getTitle();
            dto->noticeTypeId = item->getNoticeTypeId();
            dto->noticeTypeName = item->getNoticeTypeName();
            dto->allVisibleFlag = item->getAllVisibleFlag();
            dto->scheduledPublishFlag = item->getScheduledPublishFlag();
            dto->publishFlag = true;
            dto->publishTime = item->getPublishTime();
            dto->publishDate = service_support::datePart(item->getPublishTime());
            dto->author = item->getAuthor();
            dto->source = item->getSource();
            dto->documentNumber = item->getDocumentNumber();
            dto->pageViewCount = item->getPageViewCount();
            dto->userViewCount = item->getUserViewCount();
            dto->noticePushType = item->getNoticePushType();
            dto->createUserName = item->getAuthor();
            dto->createTime = item->getCreateTime();
            dto->updateTime = item->getUpdateTime();
            dto->viewFlag = item->getViewFlag();
            page->addData(dto);
        }
    }
    page->calcPages();
    return page;
}