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
#include "stdafx.h"
#include "FleetDriverInfoCache.h"
#include "Macros.h"
#include "ServerInfo.h"
#include "RedisClient.h"
#include "NacosClient.h"

#include <iostream>

// Create one singleton redis client to avoid creating it repeatedly.
namespace
{
	RedisClient createRedisClient()
	{
		ZO_CREATE_REDIS_CLIENT(rc);
		return rc;
	}

	RedisClient& getRedisClient()
	{
		static RedisClient client = createRedisClient();
		return client;
	}
}

FleetDriverInfoCache::FleetDriverInfoCache(const std::string& fid, const std::string& eid,
	uint64_t pageIndex, uint64_t pageSize)
{
	this->fid = fid;
	this->eid = eid;
	this->pageIndex = pageIndex;
	this->pageSize = pageSize;
	key = "fleet:driver:" + this->fid + ":" + this->eid + ":"
		+ std::to_string(this->pageIndex) + ":" + std::to_string(this->pageSize);
}

bool FleetDriverInfoCache::setCurrentFleetDriverInfoCache(const std::string& driverInfo, long ttl)
{
	try
	{
		RedisClient& rc = getRedisClient();

		return rc.execute<bool>([&](Redis* r) {
			// setex is atomic, so the key always gets its ttl.
			r->setex(this->key, ttl, driverInfo);
			return true;
			});
	}
	catch (const std::exception& e)
	{
		std::cerr << "redis set failed, key=" << key
			<< ", error=" << e.what() << std::endl;
		return false;
	}
	catch (...)
	{
		std::cerr << "redis set failed, key=" << key
			<< ", unknown error" << std::endl;
		return false;
	}
}

bool FleetDriverInfoCache::remCurrentFleetDriverInfoCache()
{
	try
	{
		RedisClient& rc = getRedisClient();

		return rc.execute<bool>([&](Redis* r) {
			r->del(this->key);
			// del returns 0 when the key does not exist, which also means success.
			return true;
			});
	}
	catch (const std::exception& e)
	{
		std::cerr << "redis del failed, key=" << key
			<< ", error=" << e.what() << std::endl;
		return false;
	}
	catch (...)
	{
		std::cerr << "redis del failed, key=" << key
			<< ", unknown error" << std::endl;
		return false;
	}
}

std::string FleetDriverInfoCache::getCurrentFleetDriverInfoFromCache()
{
	try
	{
		RedisClient& rc = getRedisClient();

		return rc.execute<std::string>([&](Redis* r) {
			auto value = r->get(this->key);
			return value ? *value : std::string();
			});
	}
	catch (const std::exception& e)
	{
		std::cerr << "redis get failed, key=" << key
			<< ", error=" << e.what() << std::endl;
		return {};
	}
	catch (...)
	{
		std::cerr << "redis get failed, key=" << key
			<< ", unknown error" << std::endl;
		return {};
	}
}
