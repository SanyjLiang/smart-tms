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
#ifndef _WAYBILL_SERVICE_
#define _WAYBILL_SERVICE_

#include <cstdint>
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"
#include "domain/query/waybill/WaybillQuery.h"
#include "domain/dto/PayloadDTO.h"

using namespace oatpp;

/**
 * Waybill business result codes.
 * A positive value means success, a negative value means a known business failure.
 */
constexpr int64_t WAYBILL_RESULT_OK = 1;
constexpr int64_t WAYBILL_RESULT_NOT_FOUND = -1;
constexpr int64_t WAYBILL_RESULT_LOCKED = -2;
constexpr int64_t WAYBILL_RESULT_PARAM_INVALID = -3;
constexpr int64_t WAYBILL_RESULT_DUPLICATED = -4;
constexpr int64_t WAYBILL_RESULT_DB_FAILED = -5;

/**
 * Waybill business service.
 * The service keeps the business rules and converts the database entities
 * into the data transfer objects, the controller stays thin.
 */
class WaybillService
{
public:
	// Query the loading/unloading record list of one waybill.
	// Returns null when the waybill does not exist.
	LoadUnloadRecordListDTO::Wrapper queryLoadUnloadRecordList(const LoadUnloadRecordListQuery::Wrapper& query);

	// Add one loading/unloading voucher, returns the new voucher id or a negative result code
	int64_t addVoucher(const AddLoadUnloadDTO::Wrapper& dto);

	// Query the detail of one waybill.
	// Returns null when the waybill does not exist.
	WaybillDetailDTO::Wrapper queryWaybillDetail(uint64_t waybillId, const PayloadDTO& payload);

	// 修改一条装/卸货凭证，返回凭证主键
	int64_t modifyVoucher(const ModifyLoadUnloadDTO::Wrapper& dto);
	// 修改运单铅封号，返回运单主键
	int64_t modifyLeadSeal(const ModifyLeadSealDTO::Wrapper& dto);

	// Query the loading/unloading record detail returned by the write interfaces.
	// Returns null when the voucher does not exist.
	LoadUnloadDetailDTO::Wrapper queryLoadUnloadDetail(int64_t voucherId);

};

#endif // !_WAYBILL_SERVICE_
