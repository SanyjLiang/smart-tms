#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouyiyekaixin
 @Date: 2026/11/19 10:00:00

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
#ifndef _WAYBILL_PAGE_DTO_
#define _WAYBILL_PAGE_DTO_

#include "domain/GlobalInclude.h"
#include "domain/dto/PageDTO.h"
#include "domain/dto/waybill/WaybillDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Paged waybill result.
 */
class WaybillPageDTO : public PageDTO<WaybillDTO::Wrapper>
{
    DTO_INIT(WaybillPageDTO, PageDTO<WaybillDTO::Wrapper>);

public:
    WaybillPageDTO()
    {
        pageIndex = 1;
        pageSize = 10;
        total = 1;
        pages = 1;
        rows = {};
        rows->push_back(WaybillDTO::createShared());
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_PAGE_DTO_
