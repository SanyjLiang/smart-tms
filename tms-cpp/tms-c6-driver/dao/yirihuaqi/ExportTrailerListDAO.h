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
#ifndef _EXPORT_TRAILER_LIST_DAO_
#define _EXPORT_TRAILER_LIST_DAO_

#include "BaseDAO.h"
#include <list>
#include <string>
#include "domain/do/wan/BracketDO.h"
#include "domain/query/yirihuaqi/ExportTrailerListQuery.h"

/**
 * Database access of the export trailer list business.
 */
class ExportTrailerListDAO : public BaseDAO
{
private:
	// Build the dynamic query condition and push the related parameters.
	inline std::string queryConditionBuilder(const ExportTrailerListQuery::Wrapper& query, SqlParams& params);
public:
	// Query every trailer which matches the conditions and is not deleted.
	std::list<PtrBracketDO> selectByCondition(const ExportTrailerListQuery::Wrapper& query, uint64_t enterpriseId);
};
#endif // !_EXPORT_TRAILER_LIST_DAO_
