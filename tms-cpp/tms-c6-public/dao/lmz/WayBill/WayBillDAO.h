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
#ifndef _LMZ_WAYBILL_DAO_
#define _LMZ_WAYBILL_DAO_

#include "BaseDAO.h"
#include "domain/do/lmz/WaybillDetailDO.h"
#include "domain/do/lmz/LoadingUnloadingDO.h"

class WayBillDAO : public BaseDAO
{
public:
	// Query the waybill detail by waybill id
	std::list<WaybillDetailDO> GetWayBillDetailById(long long waybillId);
	// Query the waybill number by waybill id, empty string means not exists
	string GetWaybillNumberById(long long waybillId);
	// Query the loading/unloading records, the path table stores the waybill number
	std::list<LoadingUnloadingDO> GetLoadingUnloadingByNumber(const string& waybillNumber);
};

#endif // !_LMZ_WAYBILL_DAO_