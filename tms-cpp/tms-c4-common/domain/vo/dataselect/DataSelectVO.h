/*
 Copyright Zero One Star. All rights reserved.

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

#pragma once

#include "domain/dto/dataselect/CarCostCategoryDTO.h"
#include "domain/dto/dataselect/DriverBankCardDTO.h"
#include "domain/dto/dataselect/DriverOilCardDTO.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 在途费用类目列表响应。
class CarCostCategoryListVO : public ListJsonVO<CarCostCategoryDTO::Wrapper>
{
    DTO_INIT(CarCostCategoryListVO, ListJsonVO<CarCostCategoryDTO::Wrapper>);
};

// 司机油卡列表响应，无匹配油卡时返回空数组。
class DriverOilCardListVO : public ListJsonVO<DriverOilCardDTO::Wrapper>
{
    DTO_INIT(DriverOilCardListVO, ListJsonVO<DriverOilCardDTO::Wrapper>);
};

// 司机银行卡列表响应；
class DriverBankCardListVO : public ListJsonVO<DriverBankCardDTO::Wrapper>
{
    DTO_INIT(DriverBankCardListVO, ListJsonVO<DriverBankCardDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
