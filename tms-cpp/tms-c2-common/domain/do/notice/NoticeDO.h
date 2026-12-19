#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 15:00:00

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
#ifndef _NOTICE_DO_H_
#define _NOTICE_DO_H_

#include "../DoInclude.h"

/**
 * NOTICE data object, maps to table t_notice.
 */
class NoticeDO : public BaseDO
{
	// Notice ID
    MYSQL_SYNTHESIZE(uint64_t, noticeId, NoticeId);
    // Notice type ID
    MYSQL_SYNTHESIZE(uint64_t, noticeTypeId, NoticeTypeId);
    // Push target: 1 for platform users, 2 for drivers
    MYSQL_SYNTHESIZE(int, noticePushType, NoticePushType);
    // Enterprise ID
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    // Notice title
    MYSQL_SYNTHESIZE(string, title, Title);
    // Whether the notice is visible to everyone in its target audience
    MYSQL_SYNTHESIZE(bool, allVisibleFlag, AllVisibleFlag);
    // Whether publication is scheduled
    MYSQL_SYNTHESIZE(bool, scheduledPublishFlag, ScheduledPublishFlag);
    // Publication time
    MYSQL_SYNTHESIZE(string, publishTime, PublishTime);
    // Plain-text content
    MYSQL_SYNTHESIZE(string, contentText, ContentText);
    // HTML content
    MYSQL_SYNTHESIZE(string, contentHtml, ContentHtml);
    // Attachment reference
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    // Total page views
    MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
    // Number of distinct readers
    MYSQL_SYNTHESIZE(int, userViewCount, UserViewCount);
    // Notice source
    MYSQL_SYNTHESIZE(string, source, Source);
    // Notice author
    MYSQL_SYNTHESIZE(string, author, Author);
    // Document reference number
    MYSQL_SYNTHESIZE(string, documentNumber, DocumentNumber);
    // Whether the notice is soft-deleted
    MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
    // Creator ID
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    // Last update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // Creation time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
    NoticeDO() : BaseDO("t_notice")
    {
        MYSQL_ADD_FIELD_PK("notice_id", "ull", noticeId);
        MYSQL_ADD_FIELD_NULLABLE("notice_type_id", "ull", noticeTypeId, false);
        MYSQL_ADD_FIELD_NULLABLE("notice_push_type", "i", noticePushType, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("title", "s", title, false);
        MYSQL_ADD_FIELD_NULLABLE("all_visible_flag", "b", allVisibleFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("scheduled_publish_flag", "b", scheduledPublishFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("publish_time", "dt", publishTime, false);
        MYSQL_ADD_FIELD_NULLABLE("content_text", "s", contentText, false);
        MYSQL_ADD_FIELD_NULLABLE("content_html", "s", contentHtml, false);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD_NULLABLE("page_view_count", "i", pageViewCount, false);
        MYSQL_ADD_FIELD_NULLABLE("user_view_count", "i", userViewCount, false);
        MYSQL_ADD_FIELD_NULLABLE("source", "s", source, true);
        MYSQL_ADD_FIELD_NULLABLE("author", "s", author, true);
        MYSQL_ADD_FIELD_NULLABLE("document_number", "s", documentNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "b", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<NoticeDO> PtrNoticeDO;

#endif // !_NOTICE_DO_H_
