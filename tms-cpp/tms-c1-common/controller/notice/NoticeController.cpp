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
#include "NoticeController.h"
#include "../../service/notice/NoticeService.h"
#include "../../service/syslog/SysLogService.h"
#include <iostream>
#include <stdexcept>

namespace
{
	std::string trimCopy(const std::string& value)
	{
		const std::string spaces = " \t\r\n";
		size_t begin = value.find_first_not_of(spaces);
		if (begin == std::string::npos) return "";
		size_t end = value.find_last_not_of(spaces);
		return value.substr(begin, end - begin + 1);
	}

	std::string buildParam(const NoticeQuery::Wrapper& query)
	{
		std::string param = "pageIndex=" + std::to_string(query->pageIndex ? query->pageIndex.getValue(1) : 1)
			+ "&pageSize=" + std::to_string(query->pageSize ? query->pageSize.getValue(10) : 10);
		if (query->noticeTypeId) param += "&noticeTypeId=" + std::to_string(query->noticeTypeId.getValue(0));
		if (query->title && !query->title->empty()) param += "&title=" + std::string(query->title->c_str());
		if (query->noticePushType) param += "&noticePushType=" + std::to_string(query->noticePushType.getValue(0));
		return param;
	}
}

NoticePageJsonVO::Wrapper NoticeController::execNoticeQueryAll(const NoticeQuery::Wrapper& query,
	const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request)
{
	auto jvo = NoticePageJsonVO::createShared();

	try
	{
		if (payload.getId().empty())
		{
			jvo->init(nullptr, RS_UNAUTHORIZED);
			SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeList,
				"/app/common/notice/query-all", "GET", buildParam(query), 0, syslog::msg::kFailUnauthorized);
			return jvo;
		}

		// noticePushType is required by the c8 contract; QUERY() already rejects a
		// missing value with HTTP 400. Only 1 (platform) and 2 (driver) are valid.
		int32_t pushType = query->noticePushType ? query->noticePushType.getValue(0) : 0;
		if (pushType != 1 && pushType != 2)
		{
			jvo->init(nullptr, RS_PARAMS_INVALID);
			SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeList,
				"/app/common/notice/query-all", "GET", buildParam(query), 0, syslog::msg::kFailParamInvalid);
			return jvo;
		}

		uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
		uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
		if (pageIndex < 1) pageIndex = 1;
		if (pageSize < 1) pageSize = 10;
		if (pageSize > 200) pageSize = 200;
		query->pageIndex = pageIndex;
		query->pageSize = pageSize;

		NoticeService service;
		auto page = service.listNotices(query, payload);
		if (!page)
		{
			jvo->init(nullptr, RS_SERVER_ERROR);
			SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeList,
				"/app/common/notice/query-all", "GET", buildParam(query), 0, syslog::msg::kFailServerError);
			return jvo;
		}
		jvo->success(page);
		SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeList,
			"/app/common/notice/query-all", "GET", buildParam(query), 1);
	}
	catch (const std::invalid_argument& e)
	{
		std::cerr << "[notice] /app/common/notice/query-all invalid argument: " << e.what() << std::endl;
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = e.what();
		SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeList,
			"/app/common/notice/query-all", "GET", buildParam(query), 0, syslog::msg::kFailParamInvalid);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[notice] /app/common/notice/query-all exception: " << e.what() << std::endl;
		jvo->init(nullptr, RS_SERVER_ERROR);
		SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeList,
			"/app/common/notice/query-all", "GET", buildParam(query), 0, syslog::msg::kFailServerError);
	}
	catch (...)
	{
		std::cerr << "[notice] /app/common/notice/query-all unknown exception" << std::endl;
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}

NoticeDetailJsonVO::Wrapper NoticeController::execNoticeQueryOne(const UInt64& noticeId, const PayloadDTO& payload,
	const std::shared_ptr<IncomingRequest>& request)
{
	auto jvo = NoticeDetailJsonVO::createShared();
	std::string param = "noticeId=" + std::to_string(noticeId ? noticeId.getValue(0) : 0);
	try
	{
		if (payload.getId().empty())
		{
			jvo->init(nullptr, RS_UNAUTHORIZED);
			SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeDetail,
				"/app/common/notice/query-one", "GET", param, 0, syslog::msg::kFailUnauthorized);
			return jvo;
		}
		if (!noticeId || noticeId.getValue(0) == 0)
		{
			jvo->init(nullptr, RS_PARAMS_INVALID);
			SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeDetail,
				"/app/common/notice/query-one", "GET", param, 0, syslog::msg::kFailParamInvalid);
			return jvo;
		}

		std::string ip;
		std::string userAgent;
		if (request)
		{
			auto forwarded = request->getHeader("X-Forwarded-For");
			if (forwarded && !forwarded->empty())
			{
				ip = trimCopy(forwarded->c_str());
				size_t comma = ip.find(',');
				if (comma != std::string::npos) ip = trimCopy(ip.substr(0, comma));
			}
			else
			{
				auto realIp = request->getHeader("X-Real-IP");
				if (realIp && !realIp->empty()) ip = trimCopy(realIp->c_str());
			}
			auto ua = request->getHeader("User-Agent");
			if (ua && !ua->empty()) userAgent = ua->c_str();
			// Keep values inside t_notice_view_record column limits.
			if (ip.size() > 255) ip = ip.substr(0, 255);
			if (userAgent.size() > 1000) userAgent = userAgent.substr(0, 1000);
		}

		NoticeService service;
		auto detail = service.getNoticeDetail(noticeId, payload, ip, userAgent);
		if (!detail)
		{
			// No dedicated "not found" code in this framework; RS_FAIL means nothing was found.
			jvo->init(nullptr, RS_FAIL);
			SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeDetail,
				"/app/common/notice/query-one", "GET", param, 0, syslog::msg::kFailNotFound);
			return jvo;
		}
		jvo->success(detail);
		SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeDetail,
			"/app/common/notice/query-one", "GET", param, 1);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[notice] /app/common/notice/query-one exception: " << e.what() << std::endl;
		jvo->init(nullptr, RS_SERVER_ERROR);
		SysLogService::write(payload, request, syslog::msg::kModuleNotice, syslog::msg::kContentNoticeDetail,
			"/app/common/notice/query-one", "GET", param, 0, syslog::msg::kFailServerError);
	}
	catch (...)
	{
		std::cerr << "[notice] /app/common/notice/query-one unknown exception" << std::endl;
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}
