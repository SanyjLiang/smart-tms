#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 15:42:28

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
#ifndef _WAYBILL_STATUS_DAO_
#define _WAYBILL_STATUS_DAO_
#include "BaseDAO.h"
#include "domain/do/waybill/WaybillDO.h"

/**
 * Data access of the waybill status operations (complete / cancel / settle).
 * Only query methods are extended here, insert / update / delete are inherited
 * from BaseDAO.
 */
class WaybillStatusDAO : public BaseDAO
{
public:
	/**
	 * Query one waybill by primary key.
	 * @param waybillId waybill id
	 * @return the waybill, nullptr when it does not exist
	 */
	PtrWaybillDO selectById(uint64_t waybillId);
};
#endif // !_WAYBILL_STATUS_DAO_
