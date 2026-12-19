/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/12/01 21:25:00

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
#include "CarouselService.h"
#include "DbInit.h"
#include "ServerInfo.h"
#include "YamlHelper.h"
#include "dao/home/CarouselDAO.h"

#ifdef LINUX
#include "NacosClient.h"
#include <chrono>
#include <mutex>
#endif

#include <cctype>
#include <cstdint>
#include <fstream>
#include <list>
#include <stdexcept>
#include <string>

namespace {

constexpr const char* THIRD_SERVICES_CONFIG_PATH = "./conf/third-services.yaml";
constexpr const char* FASTDFS_NGINX_KEY = "fastdfs.nginx-servers";

std::string trimAscii(const std::string& text)
{
	std::size_t begin = 0;
	while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) {
		++begin;
	}
	std::size_t end = text.size();
	while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
		--end;
	}
	return text.substr(begin, end - begin);
}

bool startsWithCaseInsensitive(const std::string& text, const char* prefix)
{
	std::size_t idx = 0;
	while (prefix[idx] != '\0') {
		if (idx >= text.size()) {
			return false;
		}
		const char lhs = static_cast<char>(std::tolower(static_cast<unsigned char>(text[idx])));
		const char rhs = static_cast<char>(std::tolower(static_cast<unsigned char>(prefix[idx])));
		if (lhs != rhs) {
			return false;
		}
		++idx;
	}
	return true;
}

std::string loadLocalFastDfsNginxServer()
{
	try {
		std::ifstream ifs(THIRD_SERVICES_CONFIG_PATH);
		if (!ifs.good()) {
			return "";
		}
		ifs.close();
		YamlHelper yaml;
		YAML::Node localNode = YAML::LoadFile(THIRD_SERVICES_CONFIG_PATH);
		return trimAscii(yaml.getString(&localNode, FASTDFS_NGINX_KEY));
	}
	catch (...) {
		return "";
	}
}

std::string loadFastDfsNginxServer()
{
#ifdef LINUX
	constexpr auto CACHE_TTL = std::chrono::seconds(60);
	static std::mutex cacheMutex;
	static std::string cachedHost;
	static std::chrono::steady_clock::time_point cacheExpireAt{};
	{
		std::lock_guard<std::mutex> lock(cacheMutex);
		if (!cachedHost.empty() && std::chrono::steady_clock::now() < cacheExpireAt) {
			return cachedHost;
		}
	}

	std::string resolvedHost;
	if (!ServerInfo::getInstance().getNacosAddr().empty()) {
		try {
			YamlHelper yaml;
			NacosClient nacosClient(
				ServerInfo::getInstance().getNacosAddr(),
				ServerInfo::getInstance().getNacosNs(),
				ServerInfo::getInstance().getNacosUser(),
				ServerInfo::getInstance().getNacosPwd());
			YAML::Node remoteNode = nacosClient.getConfig("third-services.yaml");
			resolvedHost = trimAscii(yaml.getString(&remoteNode, FASTDFS_NGINX_KEY));
		}
		catch (...) {
			// Fall back to local YAML when Nacos is unreachable or returns malformed YAML.
		}
	}
	if (resolvedHost.empty()) {
		resolvedHost = loadLocalFastDfsNginxServer();
	}
	if (!resolvedHost.empty()) {
		std::lock_guard<std::mutex> lock(cacheMutex);
		cachedHost = resolvedHost;
		cacheExpireAt = std::chrono::steady_clock::now() + CACHE_TTL;
	}
	return resolvedHost;
#else
	return loadLocalFastDfsNginxServer();
#endif
}

} // namespace

std::string CarouselService::resolveImageUrl(const std::string& imgKey, const std::string& nginxServer)
{
	const std::string trimmedKey = trimAscii(imgKey);
	if (trimmedKey.empty()) {
		return "";
	}
	if (startsWithCaseInsensitive(trimmedKey, "http://") ||
		startsWithCaseInsensitive(trimmedKey, "https://") ||
		trimmedKey[0] == '/') {
		return trimmedKey;
	}

	std::string host = trimAscii(nginxServer);
	while (!host.empty() && host.back() == '/') {
		host.pop_back();
	}
	if (host.empty()) {
		return trimmedKey;
	}

	if (startsWithCaseInsensitive(host, "http://") ||
		startsWithCaseInsensitive(host, "https://")) {
		return host + "/" + trimmedKey;
	}
	return "http://" + host + "/" + trimmedKey;
}

CarouselListDTO::Wrapper CarouselService::listBanners(
	std::uint64_t enterpriseId, const CarouselListQuery::Wrapper& query)
{
	auto data = CarouselListDTO::createShared();
	data->rows = oatpp::List<CarouselListItemDTO::Wrapper>::createShared();

	if (enterpriseId == 0ULL || !query || !query->type) {
		return data;
	}
	const v_int32 targetType = query->type.getValue(0);
	if (targetType != CarouselListQuery::PLATFORM_TYPE &&
		targetType != CarouselListQuery::DRIVER_TYPE) {
		return data;
	}
	if (!DbInit::getConnPool()) {
		throw std::runtime_error("Database connection pool is not initialized.");
	}

	// Release the pooled DB connection before loading third-party nginx host configuration.
	std::list<CarouselBannerRow> records;
	{
		CarouselDAO dao;
		records = dao.selectActiveByEnterpriseAndType(enterpriseId, targetType);
	}
	if (records.empty()) {
		return data;
	}

	const std::string nginxServer = loadFastDfsNginxServer();
	for (const CarouselBannerRow& row : records) {
		auto dto = CarouselListItemDTO::createShared();
		dto->picId = row.picId;
		dto->title = row.title;
		dto->imageUrl = resolveImageUrl(row.imgKey, nginxServer);
		dto->sequence = static_cast<v_int32>(row.seq);
		data->rows->push_back(dto);
	}
	return data;
}
