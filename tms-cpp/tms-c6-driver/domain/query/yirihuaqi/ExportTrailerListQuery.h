/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 15:00:00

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
#ifndef _EXPORT_TRAILER_LIST_QUERY_
#define _EXPORT_TRAILER_LIST_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the export trailer list function.
 * All the conditions are optional, the export always contains every matched row.
 */
class ExportTrailerListQuery : public oatpp::DTO
{
	DTO_INIT(ExportTrailerListQuery, DTO);
	// trailer number, fuzzy match
	API_DTO_FIELD_DEFAULT(String, bracketNo, ZH_WORDS_GETTER("export_trailer_list.field.bracketNo"));
	// owner of the trailer, fuzzy match
	API_DTO_FIELD_DEFAULT(String, owner, ZH_WORDS_GETTER("export_trailer_list.field.owner"));
	// audit status: 1 pending, 2 approved, 3 rejected
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("export_trailer_list.field.auditStatus"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_EXPORT_TRAILER_LIST_QUERY_
