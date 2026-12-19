/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/12/1 10:10:00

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
#include "FleetVehicleInfoCache.h"
#include "Macros.h"
#include "ServerInfo.h"
#include "RedisClient.h"
#include "NacosClient.h"

// 创建单例redis客户端，防止重复创建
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


FleetVehicleInfoCache::FleetVehicleInfoCache(const std::string& fid, const std::string& eid)
{
	this->fid = fid;
	this->eid = eid;
	key = "fleet:vehicle:" + this->fid + ":" + this->eid;
}

bool FleetVehicleInfoCache::setCurrentFleetVehicleInfoCache(const std::string& FleetVehicleInfo, long ttl)
{
	try
	{
		// 创建redis客户端
		RedisClient& rc = getRedisClient();

		return rc.execute<bool>([&](Redis* r) {
			// setex 是原子性，不用expire,否则key可能无法设置ttl
			r->setex(this->key, ttl, FleetVehicleInfo);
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

bool FleetVehicleInfoCache::remCurrentFleetVehicleInfoCache()
{
	try
	{
		// 创建redis客户端
		RedisClient& rc = getRedisClient();

		return rc.execute<bool>([&](Redis* r) {
			r->del(this->key);
			// 当key不存在时，del会返回0，也代表删除缓存成功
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

std::string FleetVehicleInfoCache::getCurrentFleetVehicleInfoFromCache()
{
	try
	{
		// 创建redis客户端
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
