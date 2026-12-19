#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#ifndef WAYBILL_DETAIL_QUERY_H
#define WAYBILL_DETAIL_QUERY_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Query object of one waybill detail.
class WaybillDetailQuery : public oatpp::DTO
{
    DTO_INIT(WaybillDetailQuery, DTO);
    // Waybill primary key
    API_DTO_FIELD_REQUIRE(UInt64, waybillId, ZH_WORDS_GETTER("waybill.detail.waybillId"), true);
public:
    // Validate the query, an empty string means valid.
    std::string validate() const
    {
        if (!waybillId || waybillId.getValue(0) == 0)
            return "waybillId is required and must be a positive integer";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // WAYBILL_DETAIL_QUERY_H
