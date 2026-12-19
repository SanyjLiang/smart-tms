#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:38:00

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
#ifndef _WAYBILL_DETAIL_DAO_H_
#define _WAYBILL_DETAIL_DAO_H_

#include "BaseDAO.h"
#include "domain/do/waybill/WaybillDetailDO.h"
#include <cstdint>
#include <string>

/**
 * Data access of the mobile waybill detail.
 */
class WaybillDetailDAO : public BaseDAO
{
public:
	// Select one waybill with the driver name and the vehicle number
	PtrWaybillDetailDO selectById(uint64_t waybillId, int64_t enterpriseId, bool lock = false);

	// Update the lead seal number of a locked waybill
	void updateLeadSealNumber(uint64_t waybillId, int64_t enterpriseId,
		const std::string& leadSealNumber,
		const std::string& updateTime);
};

#endif // !_WAYBILL_DETAIL_DAO_H_
