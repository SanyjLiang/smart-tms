#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qiling
 @Date: 2026/11/21 16:30:00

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
#ifndef _NOTICE_EMPLOYEE_DTO_H_
#define _NOTICE_EMPLOYEE_DTO_H_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Notice list item for the employee side.
 */
class NoticeEmployeeDTO : public oatpp::DTO
{
	DTO_INIT(NoticeEmployeeDTO, DTO);
	// Notice id
	API_DTO_FIELD_REQUIRE(Int64, noticeId, ZH_WORDS_GETTER("notice.field.id"), true);
	// Title
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	// Notice type id
	API_DTO_FIELD_DEFAULT(Int64, noticeTypeId, ZH_WORDS_GETTER("notice.field.type"));
	// Notice type name
	API_DTO_FIELD_DEFAULT(String, noticeTypeName, ZH_WORDS_GETTER("notice.field.typeName"));
	// Visible to all employees
	API_DTO_FIELD_DEFAULT(Boolean, allVisibleFlag, ZH_WORDS_GETTER("notice.field.allVisible"));
	// Scheduled publish flag
	API_DTO_FIELD_DEFAULT(Boolean, scheduledPublishFlag, ZH_WORDS_GETTER("notice.field.scheduled"));
	// Publish flag derived from the publish time
	API_DTO_FIELD_DEFAULT(Boolean, publishFlag, ZH_WORDS_GETTER("notice.field.publishFlag"));
	// Publish time
	API_DTO_FIELD_DEFAULT(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"));
	// Publish date
	API_DTO_FIELD_DEFAULT(String, publishDate, ZH_WORDS_GETTER("notice.field.publishDate"));
	// Author
	API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
	// Source
	API_DTO_FIELD_DEFAULT(String, source, ZH_WORDS_GETTER("notice.field.source"));
	// Document number
	API_DTO_FIELD_DEFAULT(String, documentNumber, ZH_WORDS_GETTER("notice.field.docNo"));
	// Page view count
	API_DTO_FIELD_DEFAULT(Int32, pageViewCount, ZH_WORDS_GETTER("notice.field.pv"));
	// User view count
	API_DTO_FIELD_DEFAULT(Int32, userViewCount, ZH_WORDS_GETTER("notice.field.uv"));
	// Push type
	API_DTO_FIELD_DEFAULT(Int32, noticePushType, ZH_WORDS_GETTER("notice.field.pushType"));
	// Creator name
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("notice.field.creator"));
	// Create time
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("notice.field.createTime"));
	// Update time
	API_DTO_FIELD_DEFAULT(String, updateTime, ZH_WORDS_GETTER("notice.field.updateTime"));
	// Whether the current employee has read this notice
	API_DTO_FIELD_DEFAULT(Boolean, viewFlag, ZH_WORDS_GETTER("notice.field.view"));
};

/**
 * Notice page result for the employee side.
 */
class NoticePageDTO : public PageDTO<NoticeEmployeeDTO::Wrapper>
{
	DTO_INIT(NoticePageDTO, PageDTO<NoticeEmployeeDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_EMPLOYEE_DTO_H_
