#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/26 10:00:00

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
#ifndef _NOTICE_DO_
#define _NOTICE_DO_
#include "../DoInclude.h"

/**
 *  Notice data object, maps to table t_notice.
 */
class t_noticeDO : public BaseDO
{
	// notice id
	MYSQL_SYNTHESIZE(string, noticeId, NoticeId);
	// notice type id: 1 announcement, 2 news
	MYSQL_SYNTHESIZE(string, noticeTypeId, NoticeTypeId);
	// push type: 1 platform push, 2 driver push
	MYSQL_SYNTHESIZE(int, noticePushType, NoticePushType);
	// enterprise id
	MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
	// title
	MYSQL_SYNTHESIZE(string, title, Title);
	// all visible flag
	MYSQL_SYNTHESIZE(int, allVisibleFlag, AllVisibleFlag);
	// scheduled publish flag
	MYSQL_SYNTHESIZE(int, scheduledPublishFlag, ScheduledPublishFlag);
	// publish time
	MYSQL_SYNTHESIZE(string, publishTime, PublishTime);
	// text content
	MYSQL_SYNTHESIZE(string, contentText, ContentText);
	// html content
	MYSQL_SYNTHESIZE(string, contentHtml, ContentHtml);
	// attachment
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// page view count
	MYSQL_SYNTHESIZE(int, pageViewCount, PageViewCount);
	// user view count
	MYSQL_SYNTHESIZE(int, userViewCount, UserViewCount);
	// source
	MYSQL_SYNTHESIZE(string, source, Source);
	// author
	MYSQL_SYNTHESIZE(string, author, Author);
	// document number
	MYSQL_SYNTHESIZE(string, documentNumber, DocumentNumber);
	// deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// create user id
	MYSQL_SYNTHESIZE(string, createUserId, CreateUserId);
	// update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	t_noticeDO() : BaseDO("t_notice")
	{
		MYSQL_ADD_FIELD_PK("notice_id", "s", noticeId);
		MYSQL_ADD_FIELD("notice_type_id", "s", noticeTypeId);
		MYSQL_ADD_FIELD("notice_push_type", "i", noticePushType);
		MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
		MYSQL_ADD_FIELD("title", "s", title);
		MYSQL_ADD_FIELD("all_visible_flag", "i", allVisibleFlag);
		MYSQL_ADD_FIELD("scheduled_publish_flag", "i", scheduledPublishFlag);
		MYSQL_ADD_FIELD("publish_time", "s", publishTime);
		MYSQL_ADD_FIELD("content_text", "s", contentText);
		MYSQL_ADD_FIELD("content_html", "s", contentHtml);
		MYSQL_ADD_FIELD("attachment", "s", attachment);
		MYSQL_ADD_FIELD("page_view_count", "i", pageViewCount);
		MYSQL_ADD_FIELD("user_view_count", "i", userViewCount);
		MYSQL_ADD_FIELD("source", "s", source);
		MYSQL_ADD_FIELD("author", "s", author);
		MYSQL_ADD_FIELD("document_number", "s", documentNumber);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "s", createUserId);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

typedef std::shared_ptr<t_noticeDO> PtrNoticeDO;
#endif // !_NOTICE_DO_