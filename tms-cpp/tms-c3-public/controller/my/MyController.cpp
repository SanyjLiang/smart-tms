/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/12/12 22:00:00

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
#include "MyController.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "../../service/my/AgreementService.h"
#include "../../service/my/FeedbackService.h"
#include <cstdint>
#include <iostream>
#include <string>

namespace
{
	// Parse the token user id for the syslog payload, 0 when it is absent or invalid.
	int64_t parseLogUserId(const std::string& userId)
	{
		if (userId.empty())
			return 0;
		try
		{
			return static_cast<int64_t>(std::stoll(userId));
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}

	// Call the Java syslog service to record one non-GET operation.
	// Logging failure must never break the business response.
	void sendOperatorLog(const PayloadDTO& payload, const std::string& module, const std::string& content,
		const std::string& url, const std::string& param, bool isSuccess, const std::string& failReason)
	{
		if (payload.getToken().empty())
			return;
		try
		{
			API_CLIENT_CREATE(syslogClient, syslogMapper, SyslogApiClient, "syslog");

			auto body = OperatorLogAddDTO::createShared();
			body->operateUserId = parseLogUserId(payload.getId());
			body->operateUserName = payload.getUsername().c_str();
			body->enterpriseId = payload.getEnterpriseId();
			body->module = module.c_str();
			body->content = content.c_str();
			body->url = url.c_str();
			body->method = "POST";
			body->param = param.c_str();
			body->successFlag = isSuccess ? 1 : 0;
			body->failReason = failReason.c_str();

			syslogClient->addOperatorLog(payload.getToken().c_str(), body);
		}
		catch (const std::exception& e)
		{
			std::cerr << "syslog addOperatorLog failed: " << e.what() << std::endl;
		}
	}

	// Build a short request summary for the operation log, the column limit is 500.
	std::string buildLogParam(const std::string& content, int imageCount)
	{
		std::string param = "content=" + content.substr(0, 200);
		if (imageCount >= 0)
			param += ";imageCount=" + std::to_string(imageCount);
		if (param.size() > 500)
			param = param.substr(0, 500);
		return param;
	}
}

// Query user agreement
AgreementJsonVO::Wrapper MyController::execQueryUserAgreement()
{
	auto vo = AgreementJsonVO::createShared();
	try
	{
		AgreementService service;
		vo->success(service.query("user_agreement", "user_agreement"));
	}
	catch (const std::exception& e)
	{
		vo->fail(nullptr);
		vo->message = e.what();
	}
	return vo;
}

// Query privacy policy
AgreementJsonVO::Wrapper MyController::execQueryPrivacyAgreement()
{
	auto vo = AgreementJsonVO::createShared();
	try
	{
		AgreementService service;
		vo->success(service.query("privacy_agreement", "privacy"));
	}
	catch (const std::exception& e)
	{
		vo->fail(nullptr);
		vo->message = e.what();
	}
	return vo;
}

// Submit feedback
StringJsonVO::Wrapper MyController::execAddFeedback(const FeedbackSubmitDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	auto vo = StringJsonVO::createShared();
	bool isSuccess = false;
	std::string failReason;
	std::string param;

	if (!dto)
	{
		vo->setStatus(RS_PARAMS_INVALID);
		vo->message = "request body is required";
		failReason = "request body is required";
	}
	else
	{
		const std::string content = dto->content ? dto->content->c_str() : "";
		const int imageCount = dto->imageUrlList ? static_cast<int>(dto->imageUrlList->size()) : 0;
		param = buildLogParam(content, imageCount);

		const std::string error = dto->validate();
		if (!error.empty())
		{
			vo->setStatus(RS_PARAMS_INVALID);
			vo->message = error.c_str();
			failReason = error;
		}
		else
		{
			try
			{
				FeedbackService service;
				vo->success(service.submit(dto, payload).c_str());
				isSuccess = true;
			}
			catch (const std::invalid_argument& e)
			{
				vo->setStatus(RS_PARAMS_INVALID);
				vo->message = e.what();
				failReason = e.what();
			}
			catch (const std::exception& e)
			{
				vo->setStatus(RS_FAIL);
				vo->message = e.what();
				failReason = e.what();
			}
		}
	}

	sendOperatorLog(payload, u8"我的-意见反馈", u8"提交意见反馈",
		"/app/common/mine/add-feedback", param, isSuccess, failReason);
	return vo;
}

// Submit contact customer message
StringJsonVO::Wrapper MyController::execAddCustomerService(const ContactCustomerSubmitDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	auto vo = StringJsonVO::createShared();
	bool isSuccess = false;
	std::string failReason;
	std::string param;

	if (!dto)
	{
		vo->setStatus(RS_PARAMS_INVALID);
		vo->message = "request body is required";
		failReason = "request body is required";
	}
	else
	{
		const std::string content = dto->content ? dto->content->c_str() : "";
		param = buildLogParam(content, -1);

		const std::string error = dto->validate();
		if (!error.empty())
		{
			vo->setStatus(RS_PARAMS_INVALID);
			vo->message = error.c_str();
			failReason = error;
		}
		else
		{
			try
			{
				FeedbackService service;
				vo->success(service.submitContactMessage(dto, payload).c_str());
				isSuccess = true;
			}
			catch (const std::invalid_argument& e)
			{
				vo->setStatus(RS_PARAMS_INVALID);
				vo->message = e.what();
				failReason = e.what();
			}
			catch (const std::exception& e)
			{
				vo->setStatus(RS_FAIL);
				vo->message = e.what();
				failReason = e.what();
			}
		}
	}

	sendOperatorLog(payload, u8"我的-联系客服", u8"提交联系客服留言",
		"/app/common/mine/add-customer-service", param, isSuccess, failReason);
	return vo;
}

