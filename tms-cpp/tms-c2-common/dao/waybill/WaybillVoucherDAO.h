#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:40:00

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
#ifndef _WAYBILL_VOUCHER_DAO_H_
#define _WAYBILL_VOUCHER_DAO_H_

#include "BaseDAO.h"
#include "domain/do/waybill/WaybillVoucherDO.h"
#include <cstdint>

/**
 * Data access of the load / unload voucher table t_waybill_voucher.
 */
class WaybillVoucherDAO : public BaseDAO
{
public:
	// Select the vouchers of one waybill, optionally filtered by type
	std::list<PtrWaybillVoucherDO> selectByWaybillId(
		uint64_t waybillId, int64_t enterpriseId, bool filterType, int32_t type);

	// Select one voucher by the voucher ID
	PtrWaybillVoucherDO selectById(uint64_t waybillVoucherId, int64_t enterpriseId);

	void lockOpenWaybill(uint64_t waybillId, int64_t enterpriseId);
	void updateVoucher(const WaybillVoucherDO& record);
	void updateWaybill(const WaybillVoucherDO& record, int64_t enterpriseId);
};

#endif // !_WAYBILL_VOUCHER_DAO_H_
