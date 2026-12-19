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
#ifndef _EXPORT_TRAILER_LIST_SERVICE_
#define _EXPORT_TRAILER_LIST_SERVICE_

#include <list>
#include "domain/query/yirihuaqi/ExportTrailerListQuery.h"
#include "domain/do/wan/BracketDO.h"

/**
 * Business logic of the export trailer list function.
 */
class ExportTrailerListService
{
public:
	// Query every trailer which matches the conditions.
	std::list<PtrBracketDO> listAll(const ExportTrailerListQuery::Wrapper& query, uint64_t enterpriseId);
};
#endif // !_EXPORT_TRAILER_LIST_SERVICE_
