#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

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

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class OrderDetailQuery : public oatpp::DTO
{
    DTO_INIT(OrderDetailQuery, DTO);

    API_DTO_FIELD_REQUIRE(UInt64, orderId, ZH_WORDS_GETTER("order.field.orderId"), true);
};

#include OATPP_CODEGEN_END(DTO)
