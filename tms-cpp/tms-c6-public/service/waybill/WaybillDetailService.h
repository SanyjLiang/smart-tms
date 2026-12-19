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
#ifndef _WAYBILL_DETAIL_SERVICE_H_
#define _WAYBILL_DETAIL_SERVICE_H_

#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/query/waybill/WaybillQuery.h"

/**
 * Query service of the waybill detail and load / unload records.
 */
class WaybillDetailService
{
public:
	/**
	 * Query the waybill detail.
	 * @param query query parameters
	 * @return waybill detail payload
	 */
	WaybillDetailDTO::Wrapper queryDetail(const WaybillDetailQuery::Wrapper& query);

	/**
	 * Query the load / unload record list of a waybill.
	 * @param query query parameters
	 * @return record list payload
	 */
	LoadUnloadRecordListDTO::Wrapper queryRecordList(const LoadUnloadRecordListQuery::Wrapper& query);

	/**
	 * Query one load / unload record.
	 * @param query query parameters
	 * @return record detail payload
	 */
	LoadUnloadDetailDTO::Wrapper queryLoadUnloadDetail(const LoadUnloadDetailQuery::Wrapper& query);
};
#endif // !_WAYBILL_DETAIL_SERVICE_H_
