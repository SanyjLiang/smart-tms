#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/22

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
#ifndef _NOTICEDO_H_
#define _NOTICEDO_H_
#include "./DoInclude.h"

#include <cstdint>
/**
 * Notice entity, maps table t_notice
 */
class NoticeDO : public BaseDO
{
	// Notice ID
	MYSQL_SYNTHESIZE(uint64_t, noticeId, NoticeId);
	// Notice type: 1 announcement, 2 moment
	MYSQL_SYNTHESIZE(uint64_t, noticeTypeId, NoticeTypeId);
	// Push type: 1 platform push, 2 driver push
	MYSQL_SYNTHESIZE(int, noticePushType, NoticePushType);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Title
	MYSQL_SYNTHESIZE(std::string, title, Title);
	// Whether visible to all users
	MYSQL_SYNTHESIZE(bool, allVisibleFlag, AllVisibleFlag);
	// Whether scheduled publishing is enabled
	MYSQL_SYNTHESIZE(bool, scheduledPublishFlag, ScheduledPublishFlag);
	// Publish time
	MYSQL_SYNTHESIZE(std::string, publishTime, PublishTime);
	// Plain text content
	MYSQL_SYNTHESIZE(std::string, contentText, ContentText);
	// HTML content
	MYSQL_SYNTHESIZE(std::string, contentHtml, ContentHtml);
	// Attachment
	MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
	// Page view count
	MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
	// User view count
	MYSQL_SYNTHESIZE(int, userViewCount, UserViewCount);
	// Source
	MYSQL_SYNTHESIZE(std::string, source, Source);
	// Author
	MYSQL_SYNTHESIZE(std::string, author, Author);
	// Document number
	MYSQL_SYNTHESIZE(std::string, documentNumber, DocumentNumber);
	// Deleted flag: 0 normal, 1 deleted
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
public:
	NoticeDO() : BaseDO("t_notice")
	{
		MYSQL_ADD_FIELD_PK("notice_id", "ull", noticeId);
		MYSQL_ADD_FIELD("notice_type_id", "ull", noticeTypeId);
		MYSQL_ADD_FIELD("notice_push_type", "i", noticePushType);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("title", "s", title);
		MYSQL_ADD_FIELD("all_visible_flag", "b", allVisibleFlag);
		MYSQL_ADD_FIELD("scheduled_publish_flag", "b", scheduledPublishFlag);
		MYSQL_ADD_FIELD("publish_time", "dt", publishTime);
		MYSQL_ADD_FIELD("content_text", "s", contentText);
		MYSQL_ADD_FIELD("content_html", "s", contentHtml);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD("page_view_count", "i", pageViewCount);
		MYSQL_ADD_FIELD("user_view_count", "i", userViewCount);
		MYSQL_ADD_FIELD_NULLABLE("source", "s", source, true);
		MYSQL_ADD_FIELD_NULLABLE("author", "s", author, true);
		MYSQL_ADD_FIELD_NULLABLE("document_number", "s", documentNumber, true);
		MYSQL_ADD_FIELD("deleted_flag", "b", deletedFlag);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<NoticeDO> PtrNoticeDO;

#endif // !_NOTICEDO_H_