/*
 Copyright Zero One Star. All rights reserved.

 @Author: Tanglong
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
#ifndef _FLEET_NAME_SERVICE_H_
#define _FLEET_NAME_SERVICE_H_
#include <cstdint>
#include "domain/query/common/dataselection/FleetNameQuery.h"
#include "domain/dto/common/dataselection/FleetNameDTO.h"

class FleetNameService
{
public:
    FleetNamePageDTO::Wrapper queryPage(const FleetNameQuery::Wrapper& query, const PayloadDTO& payload);
};

#endif // !_FLEET_NAME_SERVICE_H_
