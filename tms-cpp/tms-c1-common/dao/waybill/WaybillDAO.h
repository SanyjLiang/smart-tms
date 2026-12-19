#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/26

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
#ifndef _WAYBILL_DAO_
#define _WAYBILL_DAO_
#include "BaseDAO.h"
#include "../../domain/do/waybill/WaybillDO.h"

#include <cstdint>
#include <optional>
#include <string>

struct WaybillLogDictionaryValue
{
    std::string code;
    std::string name;
};

class WaybillDAO : public BaseDAO
{
public:
    PtrWaybillDO selectByNumber(const std::string& waybillNumber);
    PtrWaybillDO selectByIdForUpdate(std::int64_t waybillId);
    std::optional<WaybillLogDictionaryValue> selectLogDictionaryValue(
        const std::string& keyCode, const std::string& valueName);

    int updateLeadSeal(
        std::int64_t waybillId,
        const std::string& leadSealNumber,
        const std::string& updateTime);
};
#endif // !_WAYBILL_DAO_