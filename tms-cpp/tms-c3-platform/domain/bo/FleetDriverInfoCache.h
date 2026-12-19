#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/12/07 13:10:00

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
#ifndef _FLEETDRIVERINFOCACHE_H_
#define _FLEETDRIVERINFOCACHE_H_

#include <cstdint>
#include <string>

/**
 * Cache component of the fleet driver list, the data is stored in Redis.
 */
class FleetDriverInfoCache
{
private:
	// Fleet unique identifier
	std::string fid;
	// Enterprise unique identifier
	std::string eid;
	// Page index
	uint64_t pageIndex;
	// Page size
	uint64_t pageSize;
	// Cache key: fleet:driver:{fleetId}:{enterpriseId}:{pageIndex}:{pageSize}
	std::string key;
public:
	/**
	 * Constructor
	 * @param fid Fleet unique identifier
	 * @param eid Enterprise unique identifier
	 * @param pageIndex Current page index
	 * @param pageSize Current page size
	 */
	FleetDriverInfoCache(const std::string& fid, const std::string& eid,
		uint64_t pageIndex, uint64_t pageSize);

	/**
	 * Set the driver list page cache of the current fleet
	 * @param driverInfo Serialized driver list page
	 * @param ttl Cache time to live in seconds
	 * @return True on success, false on failure
	 */
	bool setCurrentFleetDriverInfoCache(const std::string& driverInfo, long ttl);

	/**
	 * Remove the driver list page cache of the current fleet
	 * @return True on success, false on failure
	 */
	bool remCurrentFleetDriverInfoCache();

	/**
	 * Get the driver list page cache of the current fleet
	 * @return Serialized driver list page, an empty string when it is missing
	 */
	std::string getCurrentFleetDriverInfoFromCache();
};

#endif // !_FLEETDRIVERINFOCACHE_H_
