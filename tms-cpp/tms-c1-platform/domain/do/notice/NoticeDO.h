#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/24 17:55:00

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
#include "../DoInclude.h"
#include <cstdint>

// ∂‘”¶±Ì£∫t_notice
class NoticeDO : public BaseDO {
    MYSQL_SYNTHESIZE(int64_t, noticeId, NoticeId);
    MYSQL_SYNTHESIZE(int64_t, noticeTypeId, NoticeTypeId);
    MYSQL_SYNTHESIZE(int, noticePushType, NoticePushType);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(string, title, Title);
    MYSQL_SYNTHESIZE(int, allVisibleFlag, AllVisibleFlag);
    MYSQL_SYNTHESIZE(int, scheduledPublishFlag, ScheduledPublishFlag);
    MYSQL_SYNTHESIZE(string, publishTime, PublishTime);
    MYSQL_SYNTHESIZE(string, contentText, ContentText);
    MYSQL_SYNTHESIZE(string, contentHtml, ContentHtml);
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
    MYSQL_SYNTHESIZE(int, userViewCount, UserViewCount);
    MYSQL_SYNTHESIZE(string, source, Source);
    MYSQL_SYNTHESIZE(string, author, Author);
    MYSQL_SYNTHESIZE(string, documentNumber, DocumentNumber);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
    NoticeDO() : BaseDO("t_notice") {
        MYSQL_ADD_FIELD_PK("notice_id", "ll", noticeId);
        MYSQL_ADD_FIELD("notice_type_id", "ll", noticeTypeId);
        MYSQL_ADD_FIELD("notice_push_type", "i", noticePushType);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
        MYSQL_ADD_FIELD("title", "s", title);
        MYSQL_ADD_FIELD("all_visible_flag", "i", allVisibleFlag);
        MYSQL_ADD_FIELD("scheduled_publish_flag", "i", scheduledPublishFlag);
        MYSQL_ADD_FIELD("publish_time", "dt", publishTime);
        MYSQL_ADD_FIELD("content_text", "s", contentText);
        MYSQL_ADD_FIELD("content_html", "s", contentHtml);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD("page_view_count", "i", pageViewCount);
        MYSQL_ADD_FIELD("user_view_count", "i", userViewCount);
        MYSQL_ADD_FIELD_NULLABLE("source", "s", source, true);
        MYSQL_ADD_FIELD_NULLABLE("author", "s", author, true);
        MYSQL_ADD_FIELD_NULLABLE("document_number", "s", documentNumber, true);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<NoticeDO> PtrNoticeDO;
