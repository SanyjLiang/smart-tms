#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/12/01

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
#ifndef C4_COMMON_WAYBILL_DAO_H
#define C4_COMMON_WAYBILL_DAO_H

#include <cstdint>
#include <optional>
#include <string>

/**
 * The fields of t_waybill needed by business validation.
 */
struct WaybillStateRow
{
	std::int64_t waybillId = 0;
	std::int64_t orderId = 0;
	int waybillStatus = 0;
	int submitReceiveFlag = 0;
};

/**
 * Data access of t_waybill / t_waybill_voucher / t_order.
 */
#include "domain/dto/waybill/AddLoadUnloadDTO.h"
#include "domain/dto/waybill/LoadUnloadDetailDTO.h"
#include "domain/dto/waybill/LoadUnloadRecordListItemDTO.h"
#include "domain/dto/PayloadDTO.h"

class WaybillDAO
{
public:
    static LoadUnloadRecordListDTO::Wrapper listRecords(std::uint64_t waybillId, int type);
    static LoadUnloadDetailDTO::Wrapper getRecord(std::uint64_t voucherId);
    static LoadUnloadDetailDTO::Wrapper writeRecord(const AddLoadUnloadDTO& dto, std::uint64_t voucherId, const PayloadDTO& payload);
	/**
	 * Read the state fields of one waybill.
	 * @return std::nullopt when the waybill does not exist
	 */
	static std::optional<WaybillStateRow> queryState(std::int64_t waybillId);

	/**
	 * Read business_type_code of the order that owns the waybill.
	 * @return std::nullopt when the order does not exist
	 */
	static std::optional<int> queryOrderBusinessType(std::int64_t orderId);

	/**
	 * Update lead seal number and container number of one waybill.
	 * @return affected row count
	 */
	static int updateLeadSeal(std::int64_t waybillId,
		const std::string& leadSealNumber,
		const std::string& previousLeadSealNumber, const std::string& updateTime);

	/**
	 * Count the vouchers of one waybill with the given type.
	 */
	static int countVoucher(std::int64_t waybillId, int type);

	/**
	 * Insert one voucher and touch the waybill time / weight in ONE transaction.
	 *
	 * @param type 1 = loading, 2 = unloading
	 * @param poundQuantity weight, ignored when hasPoundQuantity is false
	 * @return true when both statements are committed
	 */
	static bool saveVoucherAndUpdateWaybill(std::int64_t waybillId,
		int type,
		const std::string& attachment,
		const std::string& sceneAttachment,
		const std::string& poundListAttachment,
		const std::string& location,
		double longitude,
		double latitude,
		bool hasLocation,
		double poundQuantity,
		bool hasPoundQuantity);
};

#endif // !C4_COMMON_WAYBILL_DAO_H
