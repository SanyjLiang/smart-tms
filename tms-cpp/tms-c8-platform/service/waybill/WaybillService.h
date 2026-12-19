#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#ifndef _WAYBILL_SERVICE_H_
#define _WAYBILL_SERVICE_H_

#include <cstdint>

#include "domain/dto/waybill/WaybillPageDTO.h"
#include "domain/query/waybill/WaybillQuery.h"

/**
 * Business logic of the waybill list on the platform side.
 */
class WaybillService
{
public:
	// Query one page of the waybills of the enterprise
	WaybillPageDTO::Wrapper queryWaybills(const WaybillQuery::Wrapper& query,
		int64_t enterpriseId);
};

#endif // !_WAYBILL_SERVICE_H_
