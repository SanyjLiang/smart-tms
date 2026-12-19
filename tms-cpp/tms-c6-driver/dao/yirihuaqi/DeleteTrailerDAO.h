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
#ifndef _DELETE_TRAILER_DAO_
#define _DELETE_TRAILER_DAO_

#include "BaseDAO.h"
#include <list>
#include <string>
#include "domain/do/wan/BracketDO.h"

/**
 * Database access of the delete trailer business.
 */
class DeleteTrailerDAO : public BaseDAO
{
private:
	// Build the trailer id IN condition and push the related parameters.
	inline std::string idsConditionBuilder(const std::list<std::string>& ids, SqlParams& params);
public:
	// Count the trailers which exist in the enterprise and are not deleted yet.
	uint64_t countActiveByIds(const std::list<std::string>& ids, uint64_t enterpriseId);
	// Query one trailer by its id.
	PtrBracketDO selectById(const std::string& id);
	// Soft delete the trailers by ids, only rows of the enterprise with deleted_flag = 0 are updated.
	int softDeleteByIds(const std::list<std::string>& ids, uint64_t enterpriseId,
		uint64_t userId, const std::string& userName);
};
#endif // !_DELETE_TRAILER_DAO_
