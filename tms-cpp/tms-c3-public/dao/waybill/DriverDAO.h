#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/29 14:30:00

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
#ifndef _DRIVER_DAO_
#define _DRIVER_DAO_

#include <cstdint>
#include "BaseDAO.h"
#include "../../domain/do/DriverDO.h"

/**
 * Data access object of the driver table.
 */
class DriverDAO : public BaseDAO
{
public:
	// Query the driver name and telephone by primary key, returns null when not found
	PtrDriverDO selectNameAndTelephoneById(int64_t driverId);
};

#endif // !_DRIVER_DAO_