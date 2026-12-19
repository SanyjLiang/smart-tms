/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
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
#ifndef _WAYBILL_VOUCHER_DAO_H_
#define _WAYBILL_VOUCHER_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <list>
#include "domain/query/common/waybill/WaybillVoucherQuery.h"
#include "domain/do/common/waybill/WaybillVoucherDO.h"

class WaybillVoucherDAO : public BaseDAO
{
public:
    uint64_t countPage(const WaybillVoucherQuery::Wrapper& query);
    std::list<PtrWaybillVoucherDO> selectPage(const WaybillVoucherQuery::Wrapper& query);
    PtrWaybillVoucherDO queryById(int64_t voucherId);
    std::list<PtrWaybillVoucherDO> queryByWaybillId(int64_t waybillId);
};

#endif // !_WAYBILL_VOUCHER_DAO_H_
