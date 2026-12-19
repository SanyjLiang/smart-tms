/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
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
#ifndef _BANK_CARD_QUERY_SERVICE_H_
#define _BANK_CARD_QUERY_SERVICE_H_
#include <cstdint>
#include "domain/dto/driver/bankcard/query/BankCardDTO.h"

class BankCardQueryService
{
public:
    BankCardListDTO::Wrapper queryList(const PayloadDTO& payload);
    BankCardDTO::Wrapper queryOne(int64_t bankCardId, const PayloadDTO& payload);
};

#endif // !_BANK_CARD_QUERY_SERVICE_H_
