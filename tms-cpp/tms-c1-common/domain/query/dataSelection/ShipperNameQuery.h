#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/18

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
#ifndef _SHIPPER_NAME_QUERY_H_
#define _SHIPPER_NAME_QUERY_H_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)
class ShipperNameQuery : public PageQuery {
    DTO_INIT(ShipperNameQuery, PageQuery);
    DTO_FIELD(String, consignor) = "";
    DTO_FIELD_INFO(consignor) {
        info->description = ZH_WORDS_GETTER("data-selection.field.consignor");
    }
public:
    ShipperNameQuery() { pageIndex = 1; pageSize = 10; }
};
#include OATPP_CODEGEN_END(DTO)
#endif
