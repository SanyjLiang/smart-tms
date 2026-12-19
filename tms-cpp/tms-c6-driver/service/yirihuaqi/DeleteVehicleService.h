#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 13:36:00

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
#ifndef _DELETE_VEHICLE_SERVICE_
#define _DELETE_VEHICLE_SERVICE_

#include <list>
#include <string>

/**
 * Business logic of the delete vehicle function.
 */
class DeleteVehicleService
{
public:
	// Count the vehicles which exist in the enterprise and are not deleted yet.
	uint64_t countActive(const std::list<std::string>& ids, uint64_t enterpriseId);
	// Soft delete the vehicles, returns the affected row count.
	int removeVehicles(const std::list<std::string>& ids, uint64_t enterpriseId,
		uint64_t userId, const std::string& userName);
};
#endif // !_DELETE_VEHICLE_SERVICE_
