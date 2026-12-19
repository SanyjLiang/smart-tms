#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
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
#ifndef _WAYBILL_STATUS_DTO_
#define _WAYBILL_STATUS_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Request body of the "accept a waybill" interface.
class WaybillAcceptDTO : public oatpp::DTO
{
    DTO_INIT(WaybillAcceptDTO, DTO);
    // Waybill primary key, a decimal string
    DTO_FIELD(String, waybillId) = "2026102201";
    DTO_FIELD_INFO(waybillId) {
        info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillId");
        info->required = true;
    }
public:
    // Validate the request body, an empty string means valid.
    std::string validate() const
    {
        if (!waybillId || waybillId->empty())
            return "waybillId is required.";
        const std::string id = waybillId.getValue({});
        if (id.size() > 19 || id.find_first_not_of("0123456789") != std::string::npos ||
            id.find_first_not_of('0') == std::string::npos)
            return "waybillId must be a positive decimal string.";
        return "";
    }
};

// Request body of the "complete a waybill" interface.
class WaybillCompleteDTO : public WaybillAcceptDTO
{
    DTO_INIT(WaybillCompleteDTO, WaybillAcceptDTO);
    // Completion time, format YYYY-MM-DD HH:MM:SS
    DTO_FIELD(String, receiveGoodsTime) = "2026-11-25 10:30:00";
    DTO_FIELD_INFO(receiveGoodsTime) {
        info->description = ZH_WORDS_GETTER("driver-waybill.field.receiveGoodsTime");
        info->required = true;
    }
public:
    // Validate the request body, an empty string means valid.
    std::string validate() const
    {
        if (!receiveGoodsTime || receiveGoodsTime->size() != 19)
            return "receiveGoodsTime must use format YYYY-MM-DD HH:MM:SS.";
        for (size_t i = 0; i < receiveGoodsTime->size(); ++i)
        {
            const bool separator = i == 4 || i == 7 || i == 10 || i == 13 || i == 16;
            if (separator)
            {
                const char expected = i == 10 ? ' ' : (i == 13 || i == 16 ? ':' : '-');
                if (receiveGoodsTime->at(i) != expected)
                    return "receiveGoodsTime must use format YYYY-MM-DD HH:MM:SS.";
            }
            else if (receiveGoodsTime->at(i) < '0' || receiveGoodsTime->at(i) > '9')
                return "receiveGoodsTime must use format YYYY-MM-DD HH:MM:SS.";
        }
        return WaybillAcceptDTO::validate();
    }
};

// Response data of the accept and complete interfaces.
class WaybillStatusDTO : public oatpp::DTO
{
    DTO_INIT(WaybillStatusDTO, DTO);
    DTO_FIELD(String, waybillId) = "2026102201";
    DTO_FIELD_INFO(waybillId) {
        info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillId");
        info->required = true;
    }
    DTO_FIELD(Int32, waybillStatus) = 20;
    DTO_FIELD_INFO(waybillStatus) {
        info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillStatus");
        info->required = true;
    }
    DTO_FIELD(String, statusName) = ZH_WORDS_GETTER("driver-waybill.status.20");
    DTO_FIELD_INFO(statusName) {
        info->description = ZH_WORDS_GETTER("driver-waybill.field.statusName");
        info->required = true;
    }
    DTO_FIELD(String, receiveGoodsTime);
    DTO_FIELD_INFO(receiveGoodsTime) {
        info->description = ZH_WORDS_GETTER("driver-waybill.field.receiveGoodsTime");
        info->required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_STATUS_DTO_
