#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/12/01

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
#ifndef _DRIVER_SERVICE_H_
#define _DRIVER_SERVICE_H_

#include "domain/query/driver/DriverQuery.h"
#include "domain/dto/driver/DriverNameDTO.h"

/**
 * Business logic of the driver module.
 */
class DriverService
{
public:
    /**
     * Query one page of the driver names that match the filter conditions.
     * @param query query object that carries the filter conditions and the page settings
     * @return the page of the driver names, the pagination fields are normalized
     */
    DriverNamePageDTO::Wrapper listDriverNamePage(const DriverQuery::Wrapper& query);
};

#endif // !_DRIVER_SERVICE_H_
