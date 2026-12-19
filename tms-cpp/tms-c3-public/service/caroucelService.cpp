/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:13:11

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
#include "caroucelService.h"
#include "../dao/caroucelDAO.h"
#include "RedisClient.h"

namespace {
	// 本地虚拟机上 FastDFS nginx 的访问前缀，调试阶段先写死
	const char* const DFS_URL_PREFIX = "http://192.168.146.129:8888/";

	// 本地虚拟机上的 Redis
	const char* const REDIS_HOST = "192.168.146.129";
	const int         REDIS_PORT = 6379;
	const char* const REDIS_PASSWORD = "01star";

	// 进程内单例，避免每个请求都新建连接池和连Nacos
	RedisClient& getRedis()
	{
		static RedisClient client(REDIS_HOST, REDIS_PORT, REDIS_PASSWORD);
		return client;
	}
}

caroucelListDTO::Wrapper caroucelService::listAll(const caroucelQuery::Wrapper& query, const PayloadDTO& payload)
{
	// 初始化用于序列化和反序列化的mapper
	static const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();

	// 缓存key：caroucel:v1:{企业id}:{投放类型}
	const int32_t type = query->type ? *(query->type) : 1;
	const std::string key = "caroucel:v1:" + std::to_string(payload.getEnterpriseId())
		+ ":" + std::to_string(type);

	// 先查redis缓存，Redis不可用时降级为直接查库
	try
	{
		std::string json = getRedis().execute<std::string>([&](sw::redis::Redis* r) {
			auto v = r->get(key);
			return v ? *v : std::string();
		});
		if (!json.empty() && json != "null")
		{
			auto cached = mapper->readFromString<caroucelListDTO::Wrapper>(json);
			if (cached) return cached;
		}
	}
	catch (const std::exception& e)
	{
		cerr << "redis get failed: " << e.what() << endl;
	}

	// 到mysql中去查询数据
	caroucelDAO dao;
	auto res = dao.selectByApptype(query, payload);

	auto listdto = caroucelListDTO::createShared();
	listdto->rows = oatpp::List<caroucelDTO::Wrapper>::createShared();

	//组装listdto
	for (auto& carouceldo : res)
	{
		auto dto = caroucelDTO::createShared();
		dto->picId = carouceldo.getPicId();
		dto->title = carouceldo.getTitle().c_str();
		// 图片完整访问地址 = 前缀 + img_key
		dto->imageUrl = (std::string(DFS_URL_PREFIX) + carouceldo.getImgKey()).c_str();
		dto->sequence = (v_int32) carouceldo.getSeq();
		listdto->rows->emplace_back(dto);
	}

	// 写入redis缓存，空结果也缓存（TTL短一点），防止缓存穿透
	try
	{
		auto js = mapper->writeToString(listdto);
		const int ttl = res.empty() ? 10 : 60;
		getRedis().execute<bool>([&](sw::redis::Redis* r) {
			r->setex(key, ttl, *js);
			return true;
		});
	}
	catch (const std::exception& e)
	{
		cerr << "redis set failed: " << e.what() << endl;
	}

	return listdto;
}