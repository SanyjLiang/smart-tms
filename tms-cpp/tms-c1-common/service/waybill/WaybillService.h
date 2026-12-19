#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2022/10/27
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
#include "../../domain/dto/waybill/WaybillSealDTO.h"
#include "../../domain/dto/waybill/WaybillLoadUnloadAddDTO.h"
#include "../../domain/dto/waybill/WaybillLoadUnloadModifyDTO.h"
#include "../../domain/vo/waybill/WaybillLoadUnloadVO.h"
#include <string>
#include <optional>
#include <cstdint>

class PayloadDTO;

struct LeadSealUpdateResult {
    std::int64_t waybillId;
    std::optional<std::string> oldSealNumber;
    std::string newSealNumber;
    bool changed;
    std::string updateTime;
};

struct LoadUnloadWriteResult {
    WaybillLoadUnloadVO::Wrapper data;
    std::int64_t waybillId;
    bool changed;
};

class WaybillService
{
public:
    std::optional<LoadUnloadWriteResult> addLoadUnload(
        const WaybillLoadUnloadAddDTO::Wrapper& dto,
        const PayloadDTO& payload, std::string& error);

    std::optional<LoadUnloadWriteResult> modifyLoadUnload(
        const WaybillLoadUnloadModifyDTO::Wrapper& dto,
        const PayloadDTO& payload, std::string& error);

    std::optional<LeadSealUpdateResult> modifyLeadSeal(
        const WaybillSealDTO::Wrapper& dto, std::string& error);
};
#endif // !_WAYBILL_SERVICE_