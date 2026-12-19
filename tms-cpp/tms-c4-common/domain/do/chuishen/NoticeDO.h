#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouhongyu
 @Date: 2026/11/25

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
#ifndef C4_COMMON_NOTICE_DO_H
#define C4_COMMON_NOTICE_DO_H

#include "../DoInclude.h"
#include <cstdint>

class NoticeDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, noticeId, NoticeId);
    MYSQL_SYNTHESIZE(std::int64_t, noticeTypeId, NoticeTypeId);
    MYSQL_SYNTHESIZE(int, noticePushType, NoticePushType);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::string, title, Title);
    MYSQL_SYNTHESIZE(std::uint32_t, allVisibleFlag, AllVisibleFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, scheduledPublishFlag, ScheduledPublishFlag);
    MYSQL_SYNTHESIZE(std::string, publishTime, PublishTime);
    MYSQL_SYNTHESIZE(std::string, contentText, ContentText);
    MYSQL_SYNTHESIZE(std::string, contentHtml, ContentHtml);
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
    MYSQL_SYNTHESIZE(int, userViewCount, UserViewCount);
    MYSQL_SYNTHESIZE(std::string, source, Source);
    MYSQL_SYNTHESIZE(std::string, author, Author);
    MYSQL_SYNTHESIZE(std::string, documentNumber, DocumentNumber);
    MYSQL_SYNTHESIZE(std::uint32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    NoticeDO() : BaseDO("t_notice")
    {
        MYSQL_ADD_FIELD_PK("notice_id", "ll", noticeId);
        MYSQL_ADD_FIELD_NULLABLE("notice_type_id", "ll", noticeTypeId, false);
        MYSQL_ADD_FIELD_NULLABLE("notice_push_type", "i", noticePushType, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("title", "s", title, false);
        MYSQL_ADD_FIELD_NULLABLE("all_visible_flag", "ui", allVisibleFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("scheduled_publish_flag", "ui", scheduledPublishFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("publish_time", "dt", publishTime, false);
        MYSQL_ADD_FIELD_NULLABLE("content_text", "s", contentText, false);
        MYSQL_ADD_FIELD_NULLABLE("content_html", "s", contentHtml, false);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD_NULLABLE("page_view_count", "i", pageViewCount, false);
        MYSQL_ADD_FIELD_NULLABLE("user_view_count", "i", userViewCount, false);
        MYSQL_ADD_FIELD_NULLABLE("source", "s", source, true);
        MYSQL_ADD_FIELD_NULLABLE("author", "s", author, true);
        MYSQL_ADD_FIELD_NULLABLE("document_number", "s", documentNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "ui", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    NoticeDO(NoticeDO&&) = delete;
    NoticeDO& operator=(NoticeDO&&) = delete;
};

using PtrNoticeDO = std::shared_ptr<NoticeDO>;

#endif // C4_COMMON_NOTICE_DO_H
