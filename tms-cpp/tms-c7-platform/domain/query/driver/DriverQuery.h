#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/24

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

#ifndef _DRIVER_QUERY_
#define _DRIVER_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver list query object, aligned with reference system DriverQueryForm.
 */
class DriverQuery : public PageQuery
{
	DTO_INIT(DriverQuery, PageQuery);

	API_DTO_FIELD_DEFAULT(String, keyWords, ZH_WORDS_GETTER("driver.query.field.key-words"));
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("driver.query.field.driver-name"));
	API_DTO_FIELD_DEFAULT(String, drivingLicense, ZH_WORDS_GETTER("driver.query.field.driving-license"));
	API_DTO_FIELD_DEFAULT(String, shorthandCode, ZH_WORDS_GETTER("driver.query.field.shorthand-code"));
	API_DTO_FIELD_DEFAULT(Int32, businessMode, ZH_WORDS_GETTER("driver.query.field.business-mode"));
	API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("driver.query.field.status"));
	API_DTO_FIELD_DEFAULT(Boolean, deletedFlag, ZH_WORDS_GETTER("driver.query.field.deleted-flag"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("driver.query.field.audit-status"));
	API_DTO_FIELD_DEFAULT(Int32, createUserType, ZH_WORDS_GETTER("driver.query.field.create-user-type"));
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("driver.query.field.create-user-name"));
	API_DTO_FIELD_DEFAULT(String, createStartTime, ZH_WORDS_GETTER("driver.query.field.create-start-time"));
	API_DTO_FIELD_DEFAULT(String, createEndTime, ZH_WORDS_GETTER("driver.query.field.create-end-time"));
	API_DTO_FIELD_DEFAULT(String, idCardStartTime, ZH_WORDS_GETTER("driver.query.field.id-card-start-time"));
	API_DTO_FIELD_DEFAULT(String, idCardEndTime, ZH_WORDS_GETTER("driver.query.field.id-card-end-time"));
	API_DTO_FIELD_DEFAULT(String, birthdayStartTime, ZH_WORDS_GETTER("driver.query.field.birthday-start-time"));
	API_DTO_FIELD_DEFAULT(String, birthdayEndTime, ZH_WORDS_GETTER("driver.query.field.birthday-end-time"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_QUERY_
