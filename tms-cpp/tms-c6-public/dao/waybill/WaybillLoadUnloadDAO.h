#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#ifndef _WAYBILL_LOAD_UNLOAD_DAO_H_
#define _WAYBILL_LOAD_UNLOAD_DAO_H_

#include "BaseDAO.h"
#include <cstdint>
#include <list>
#include <string>

/**
 * Read model of the waybill row used by the detail endpoint.
 */
struct WaybillDetailRow
{
	bool found = false;
	uint64_t waybillId = 0;
	std::string waybillNumber;
	int waybillStatus = 0;
	std::string routeName;
	std::string leadSealNumber;
	std::string driverName;
	std::string vehicleNumber;
};

/**
 * Read model of the load / unload record row.
 */
struct WaybillVoucherRow
{
	uint64_t voucherId = 0;
	uint64_t waybillId = 0;
	int type = 0;
	std::string attachment;
	std::string sceneAttachment;
	std::string poundListAttachment;
	std::string location;
	std::string longitude;
	std::string latitude;
	std::string createTime;
	uint64_t createUserId = 0;
	std::string createUserName;
	int createUserType = 0;
	std::string createUserTypeDesc;
};

/**
 * Data access of the waybill and load / unload record tables.
 */
class WaybillLoadUnloadDAO : public BaseDAO
{
public:
	/**
	 * Query the waybill detail row with driver and vehicle names.
	 * @param waybillId waybill id
	 * @param row output row, row.found is false when the waybill does not exist
	 * @return true when the query is executed successfully
	 */
	bool selectWaybillDetail(uint64_t waybillId, WaybillDetailRow& row);

	/**
	 * Query the waybill status and lead seal number.
	 * @param waybillId waybill id
	 * @param waybillStatus output status
	 * @param leadSealNumber output lead seal number
	 * @return true when the waybill exists
	 */
	bool selectWaybillStatus(uint64_t waybillId, int& waybillStatus, std::string& leadSealNumber);

	/**
	 * Query the load / unload record list of a waybill.
	 * @param waybillId waybill id
	 * @param filterType whether the type filter takes effect
	 * @param type load / unload type
	 * @return record list ordered by operate time
	 */
	std::list<WaybillVoucherRow> selectVoucherList(uint64_t waybillId, bool filterType, int32_t type);

	/**
	 * Query one load / unload record by voucher id.
	 * @param voucherId voucher id
	 * @param row output row, row.voucherId is zero when the record does not exist
	 * @return true when the query is executed successfully
	 */
	bool selectVoucher(uint64_t voucherId, WaybillVoucherRow& row);

	/**
	 * Count the records of a waybill with the given type.
	 * @param waybillId waybill id
	 * @param type load / unload type
	 * @return record count
	 */
	int64_t countVoucherByType(uint64_t waybillId, int type);

	/**
	 * Insert a load / unload record.
	 * @param row record values, row.voucherId must be filled before inserting
	 * @return true when a row is inserted
	 */
	bool insertVoucher(WaybillVoucherRow& row);

	/**
	 * Update the editable fields of a load / unload record.
	 * @param row record values, voucherId and waybillId are used as the locating condition
	 * @return affected row count
	 */
	int updateVoucher(const WaybillVoucherRow& row);

	/**
	 * Update the lead seal number of a waybill.
	 * @param waybillId waybill id
	 * @param leadSealNumber new lead seal number
	 * @param updateTime update time text
	 * @return affected row count
	 */
	int updateLeadSealNumber(uint64_t waybillId, const std::string& leadSealNumber, const std::string& updateTime);

	/**
	 * Generate a voucher id.
	 * @return positive voucher id
	 */
	uint64_t nextVoucherId();
};
#endif // !_WAYBILL_LOAD_UNLOAD_DAO_H_
