#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#ifndef _WAYBILL_DAO_H_
#define _WAYBILL_DAO_H_

#include "BaseDAO.h"
#include "domain/do/waybill/WaybillListDO.h"
#include "domain/query/waybill/WaybillQuery.h"

#include <cstdint>
#include <list>
#include <string>

/**
 * Data access of the waybill list on the platform side.
 */
class WaybillDAO : public BaseDAO
{
public:
	// Count the waybills matching the condition
	uint64_t count(const WaybillQuery::Wrapper& query, int64_t enterpriseId);

	// Select one page of the waybills matching the condition
	std::list<PtrWaybillListDO> selectWithPage(const WaybillQuery::Wrapper& query,
		int64_t enterpriseId);

private:
	// Append the join and the where clause, and push the matching parameters
	std::string buildQuery(const WaybillQuery::Wrapper& query, int64_t enterpriseId,
		SqlParams& params) const;
};

#endif // !_WAYBILL_DAO_H_
