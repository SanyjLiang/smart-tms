/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/19

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/

#include "stdafx.h"
#include "HomeController.h"
#include "../../service/home/HomeService.h"
#include "../../service/syslog/SysLogService.h"
#include <exception>
#include <stdexcept>
#include <iostream>

BannerListJsonVO::Wrapper HomeController::execQueryAll(const PayloadDTO& payload, const oatpp::Int32& type,
	const std::shared_ptr<IncomingRequest>& request)
{
	auto jvo = BannerListJsonVO::createShared();
	std::string param;
	if (type) param = "type=" + std::to_string(type.getValue(1));

	if (payload.getId().empty()) {
		jvo->init(nullptr, RS_UNAUTHORIZED);
		SysLogService::write(payload, request, syslog::msg::kModuleHome, syslog::msg::kContentBannerList,
			"/app/common/home/query-all", "GET", param, 0, syslog::msg::kFailUnauthorized);
		return jvo;
	}

	try {
		jvo->success(HomeService().bannerList(payload, type));
		SysLogService::write(payload, request, syslog::msg::kModuleHome, syslog::msg::kContentBannerList,
			"/app/common/home/query-all", "GET", param, 1);
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "[app/common/home/query-all] invalid argument: " << e.what() << std::endl;
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = e.what();
		SysLogService::write(payload, request, syslog::msg::kModuleHome, syslog::msg::kContentBannerList,
			"/app/common/home/query-all", "GET", param, 0, syslog::msg::kFailParamInvalid);
	}
	catch (const std::exception& e) {
		std::cerr << "[app/common/home/query-all] " << e.what() << std::endl;
		jvo->init(nullptr, RS_SERVER_ERROR);
		SysLogService::write(payload, request, syslog::msg::kModuleHome, syslog::msg::kContentBannerList,
			"/app/common/home/query-all", "GET", param, 0, syslog::msg::kFailServerError);
	}
	return jvo;
}
