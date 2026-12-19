/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "stdafx.h"
#include "HomeService.h"
#include "../../dao/common/EmployeeDAO.h"
#include "../../dao/home/PicDAO.h"
#include "ServerInfo.h"
#include <string>
#include <stdexcept>

namespace
{
	// c8 carousel contract: absolute URLs are kept, other keys are served by
	// the picture service on port 8088 of the configured DB host.
	std::string buildImageUrl(const std::string& imgKey)
	{
		if (imgKey.empty()) return "";
		if (imgKey.rfind("http://", 0) == 0 || imgKey.rfind("https://", 0) == 0) return imgKey;

		std::string host = ServerInfo::getInstance().getDbHost();
		if (host.empty()) host = "127.0.0.1";
		return "http://" + host + ":8088/" + imgKey;
	}
}

BannerListDTO::Wrapper HomeService::bannerList(const PayloadDTO& payload, const oatpp::Int32& type)
{
	auto bannerList = BannerListDTO::createShared();

	std::string enterpriseId = EmployeeDAO().queryEnterpriseId(payload.getId());
	if (enterpriseId.empty()) return bannerList;

	int64_t enterpriseIdValue = 0;
	try {
		enterpriseIdValue = std::stoll(enterpriseId);
	}
	catch (const std::exception&) {
		return bannerList;
	}
	if (enterpriseIdValue <= 0) return bannerList;

	// c8 contract: type is optional and defaults to the platform side (1).
	int32_t bannerType = 1;
	if (type) bannerType = type.getValue(1);
	if (bannerType <= 0) throw std::invalid_argument("type must be a positive integer");

	PicDAO dao;
	auto pics = dao.selectEnabled(enterpriseIdValue, bannerType);
	if (pics.empty()) return bannerList;

	for (const auto& pic : pics) {
		auto dto = BannerDTO::createShared();
		dto->picId = static_cast<v_uint64>(pic.getPicId());
		// Keep the raw t_pic.title value (for example "司机"), never invent it.
		dto->title = pic.getTitle();
		const std::string imageUrl = buildImageUrl(pic.getImgKey());
		dto->imageUrl = imageUrl.c_str();
		// c8 contract: sequence comes from the pic "sort" field.
		// The local schema names that column t_pic.seq (there is no t_pic.sort).
		dto->sequence = static_cast<v_int32>(pic.getSeq());
		bannerList->rows->push_back(dto);
	}
	return bannerList;
}
