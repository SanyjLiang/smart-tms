/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
#ifndef _WAYBILL_SEAL_NUMBER_SERVICE_H_
#define _WAYBILL_SEAL_NUMBER_SERVICE_H_
#include <cstdint>
#include "domain/dto/common/waybill/WaybillSealNumberDTO.h"

class WaybillSealNumberService
{
public:
    // updateTime is an output parameter, it is returned to the client
    bool modifySealNumber(const WaybillSealNumberDTO::Wrapper& dto, const PayloadDTO& payload, std::string& updateTime);
};

#endif // !_WAYBILL_SEAL_NUMBER_SERVICE_H_
