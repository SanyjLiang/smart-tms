/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
#ifndef _DRIVER_BANK_SELECTION_SERVICE_H_
#include "domain/GlobalInclude.h"
#define _DRIVER_BANK_SELECTION_SERVICE_H_
#include <cstdint>
#include "domain/query/common/dataselection/DriverBankQuery.h"
#include "domain/dto/common/dataselection/DriverBankDTO.h"

class DriverBankSelectionService
{
public:
    oatpp::List<DriverBankDTO::Wrapper> queryByDriver(const DriverBankQuery::Wrapper& query, const PayloadDTO& payload);
};

#endif // !_DRIVER_BANK_SELECTION_SERVICE_H_
