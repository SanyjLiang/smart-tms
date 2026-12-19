#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/27 20:15:00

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
#ifndef _WAYBILL_DAO_
#define _WAYBILL_DAO_

#include <cstdint>
#include "BaseDAO.h"
#include "../../domain/do/WaybillDO.h"

/**
 * Data access object of the waybill table.
 */
class WaybillDAO : public BaseDAO
{
public:
	// Query the waybill primary key and status by primary key, returns null when not found
	PtrWaybillDO selectStatusById(uint64_t waybillId);
	// Query the waybill fields used by the detail interface, returns null when not found
	PtrWaybillDO selectDetailById(uint64_t waybillId);
	// Count the waybill rows by primary key
	uint64_t countByWaybillId(uint64_t waybillId);
	// Count the waybills that are still editable (status 50 means canceled)
	uint64_t countEditableByWaybillId(uint64_t waybillId);	
	
	// 修改运单铅封号，返回受影响行数
	int updateLeadSealNumber(uint64_t waybillId, const std::string& leadSealNumber);

	// Write the loading/unloading time and pound weight of one waybill.
	// type 1/101 updates the loading columns (load_time, load_pound_list_quantity),
	// type 2/102 updates the unloading columns, returns the affected row count.
	int updateLoadUnloadInfo(uint64_t waybillId, int32_t type,
		const std::string& operateTime, double poundWeight);


};

#endif // !_WAYBILL_DAO_
