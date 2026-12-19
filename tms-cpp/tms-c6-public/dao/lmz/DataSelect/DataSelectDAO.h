#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _LMZ_DATA_SELECT_DAO_DATA_SELECT_DAO_
#define _LMZ_DATA_SELECT_DAO_DATA_SELECT_DAO_

#include "BaseDAO.h"
#include "domain/do/lmz/ShipperNameDO.h"

class DataSelectDAO : public BaseDAO
{
public:
	// Check whether the enterprise exists and is not deleted
	uint64_t CountEnterprise(long long enterpriseId);
	// Count the shippers of one enterprise, keywords is optional
	uint64_t CountShipperName(long long enterpriseId, const string& keywords);
	// Query one page of the shipper name list
	std::list<ShipperNameDO> GetShipperNamePage(long long enterpriseId,
												const string& keywords,
												uint64_t offset,
												uint64_t pageSize);
};

#endif // !_LMZ_DATA_SELECT_DAO_DATA_SELECT_DAO_