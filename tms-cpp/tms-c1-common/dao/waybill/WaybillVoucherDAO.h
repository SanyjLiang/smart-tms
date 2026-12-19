#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/28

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
#ifndef _WAYBILLVOUCHER_DAO_
#define _WAYBILLVOUCHER_DAO_
#include "BaseDAO.h"
#include "../../domain/do/waybill/WaybillVoucherDO.h"
#include "../../domain/do/waybill/WaybillDO.h"
#include <string>
#include <cstdint>

class WaybillVoucherDAO : public BaseDAO
{
public:
    PtrWaybillVoucherDO selectById(std::int64_t voucherId);
    PtrWaybillDO lockWaybillById(std::int64_t waybillId);
    PtrWaybillDO lockWaybillByVoucherId(std::int64_t voucherId);
    bool exists(std::int64_t waybillId, std::int32_t type);
};
#endif // !_WAYBILLVOUCHER_DAO_