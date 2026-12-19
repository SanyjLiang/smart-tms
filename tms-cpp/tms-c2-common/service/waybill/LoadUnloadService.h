#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:50:00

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
#ifndef _LOAD_UNLOAD_SERVICE_H_
#define _LOAD_UNLOAD_SERVICE_H_

#include "domain/query/waybill/LoadUnloadRecordListQuery.h"
#include "domain/query/waybill/LoadUnloadDetailQuery.h"
#include "domain/dto/waybill/LoadUnloadRecordListItemDTO.h"
#include "domain/dto/waybill/LoadUnloadDetailDTO.h"
#include "domain/dto/waybill/AddLoadUnloadDTO.h"
#include "domain/dto/waybill/ModifyLoadUnloadDTO.h"
#include "domain/dto/PayloadDTO.h"

/**
 * Business logic of the load / unload vouchers of one waybill.
 */
class LoadUnloadService
{
public:
	// Query the load / unload record list of one waybill
	LoadUnloadRecordListDTO::Wrapper queryRecordList(
		const LoadUnloadRecordListQuery::Wrapper& query, int64_t enterpriseId);

	// Query one load / unload record by the voucher ID
	LoadUnloadDetailDTO::Wrapper queryDetail(
		const LoadUnloadDetailQuery::Wrapper& query, int64_t enterpriseId);

	// Add a load / unload record of one waybill
	LoadUnloadDetailDTO::Wrapper addRecord(
		const AddLoadUnloadDTO::Wrapper& dto,
		const PayloadDTO& payload);

	// Modify an existing load / unload record
	LoadUnloadDetailDTO::Wrapper modifyRecord(
		const ModifyLoadUnloadDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#endif // !_LOAD_UNLOAD_SERVICE_H_
