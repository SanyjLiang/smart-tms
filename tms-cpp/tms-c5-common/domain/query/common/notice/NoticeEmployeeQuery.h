#pragma once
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
#ifndef _NOTICE_EMPLOYEE_QUERY_H_
#define _NOTICE_EMPLOYEE_QUERY_H_

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object for the employee notice list.
 * Pagination fields pageIndex and pageSize are inherited from PageQuery.
 */
class NoticeEmployeeQuery : public PageQuery
{
	DTO_INIT(NoticeEmployeeQuery, PageQuery);
	// Notice push type, 1 for the platform/employee side, 2 for drivers
	API_DTO_FIELD_REQUIRE(Int32, noticePushType, ZH_WORDS_GETTER("notice.field.noticePushType"), true);
	// Title keyword
	API_DTO_FIELD_DEFAULT(String, title, ZH_WORDS_GETTER("notice.field.title"));
	// Keyword matched against title, author, document number and source
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("notice.field.keywords"));
	// Notice type id
	API_DTO_FIELD_DEFAULT(Int64, noticeTypeId, ZH_WORDS_GETTER("notice.field.type"));
	// Publish date begin, format yyyy-MM-dd
	API_DTO_FIELD_DEFAULT(String, publishTimeBegin, ZH_WORDS_GETTER("notice.field.begin"));
	// Publish date end, format yyyy-MM-dd
	API_DTO_FIELD_DEFAULT(String, publishTimeEnd, ZH_WORDS_GETTER("notice.field.end"));
	// Only return notices not read by the current employee
	API_DTO_FIELD_DEFAULT(Boolean, notViewFlag, ZH_WORDS_GETTER("notice.field.notView"));
	// Enterprise id, filled by the backend from the token and never trusted from the client
	API_DTO_FIELD_DEFAULT(Int64, enterpriseId, ZH_WORDS_GETTER("notice.field.enterprise"));

public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		auto isDate = [](const String& value) {
			if (!value || value->size() != 10 || value->at(4) != '-' || value->at(7) != '-')
				return false;
			for (size_t i = 0; i < value->size(); ++i)
			{
				if (i == 4 || i == 7)
					continue;
				if (value->at(i) < '0' || value->at(i) > '9')
					return false;
			}
			return true;
		};
		if (!pageIndex || pageIndex.getValue(0) == 0)
			return "pageIndex must be greater than 0.";
		if (!pageSize || pageSize.getValue(0) == 0 || pageSize.getValue(0) > 500)
			return "pageSize must be between 1 and 500.";
		if (!noticePushType || (noticePushType.getValue(0) != 1 && noticePushType.getValue(0) != 2))
			return "noticePushType must be 1 or 2.";
		if (title && title->size() > 200)
			return "title must not exceed 200 characters.";
		if (keywords && keywords->size() > 100)
			return "keywords must not exceed 100 characters.";
		if (noticeTypeId && noticeTypeId.getValue(0) <= 0)
			return "noticeTypeId must be greater than 0.";
		if (enterpriseId && enterpriseId.getValue(0) <= 0)
			return "enterpriseId must be greater than 0.";
		if (publishTimeBegin && !publishTimeBegin->empty() && !isDate(publishTimeBegin))
			return "publishTimeBegin must use format YYYY-MM-DD.";
		if (publishTimeEnd && !publishTimeEnd->empty() && !isDate(publishTimeEnd))
			return "publishTimeEnd must use format YYYY-MM-DD.";
		if (publishTimeBegin && publishTimeEnd && !publishTimeBegin->empty() && !publishTimeEnd->empty() &&
			publishTimeBegin.getValue({}) > publishTimeEnd.getValue({}))
			return "publishTimeBegin must not be later than publishTimeEnd.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_NOTICE_EMPLOYEE_QUERY_H_
