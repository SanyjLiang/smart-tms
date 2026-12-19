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
#ifndef _WAYBILL_VOUCHER_DAO_
#define _WAYBILL_VOUCHER_DAO_

#include <cstdint>
#include <list>
#include "BaseDAO.h"
#include "../../domain/do/WaybillVoucherDO.h"

/**
 * Data access object of the loading/unloading voucher table.
 */
class WaybillVoucherDAO : public BaseDAO
{
public:
	// Count the voucher records of one waybill
	uint64_t countByWaybillId(uint64_t waybillId);

	// Query the voucher records of one waybill, newest record first.
	// When filterType is true only the rows whose type equals the given type are returned.
	std::list<WaybillVoucherDO> selectByWaybillId(uint64_t waybillId, bool filterType, int32_t type);

	// Count the voucher records of one waybill with the given voucher type
	uint64_t countByWaybillIdAndType(uint64_t waybillId, int32_t type);

	// Insert one voucher record, the caller must assign the primary key first
	int insertVoucher(const WaybillVoucherDO& data);

	// Query one voucher record by primary key, kept for the modify interface
	PtrWaybillVoucherDO selectById(uint64_t waybillVoucherId);
	// 按主键更新凭证，只更新已赋值的字段
	int updateVoucher(const WaybillVoucherDO& data);

};

#endif // !_WAYBILL_VOUCHER_DAO_
