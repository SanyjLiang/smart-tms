/*
 Copyright Zero One Star. All rights reserved.

 @Author: yourname
 @Date: 2026/11/19 21:00:00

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
#include "mycontroller.h"
#include "domain/vo/agreement/AgreementJsonVO.h"
#include "service/systemconfig/AgreementService.h"
#include "service/my_service/FeedbackService.h"
#include "service/contactcustomer/ContactCustomerService.h"
#include "service/syslog/SysLogService.h"
#include "service/syslog/SysLogMessages.h"

#include <iostream>
#include <string>

namespace
{
	// Unified paths, kept in one place because they are also written to the log.
	constexpr const char* kPathAgreement = "/app/common/mine/query-user-agreement";
	constexpr const char* kPathPrivacy = "/app/common/mine/query-privacy-policy";
	constexpr const char* kPathFeedback = "/app/common/mine/add-feedback";
	constexpr const char* kPathContact = "/app/common/mine/add-customer-service";
}

AgreementJsonVO::Wrapper MyController::execGetAgreement(
	const std::shared_ptr<IncomingRequest>& request,
	const PayloadDTO& payload,
	const std::string& type)
{
	auto vo = AgreementJsonVO::createShared();
	const bool isAgreement = (type == "user_agreement");
	const char* path = isAgreement ? kPathAgreement : kPathPrivacy;
	const char* content = isAgreement ? syslog::msg::kContentAgreement : syslog::msg::kContentPrivacy;

	try
	{
		vo->success(AgreementService().getContentByType(type));
		SysLogService::write(payload, request, syslog::msg::kModuleMine, content,
			path, "GET", "", 1);
	}
	catch (const std::invalid_argument& e)
	{
		std::cerr << "[" << path << "] invalid argument: " << e.what() << std::endl;
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = oatpp::String(e.what());
		SysLogService::write(payload, request, syslog::msg::kModuleMine, content,
			path, "GET", "", 0, syslog::msg::kFailParamInvalid);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[" << path << "] " << e.what() << std::endl;
		vo->init(nullptr, RS_SERVER_ERROR);
		vo->message = oatpp::String(e.what());
		SysLogService::write(payload, request, syslog::msg::kModuleMine, content,
			path, "GET", "", 0, syslog::msg::kFailServerError);
	}
	return vo;
}

StringJsonVO::Wrapper MyController::execSubmitFeedback(
	const FeedbackSubmitDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	auto vo = StringJsonVO::createShared();

	// BODY_DTO handlers have no IncomingRequest, so path/method are passed
	// explicitly and ip/User-Agent stay empty. SysLogService::write never
	// changes the business result.
	try
	{
		const std::string feedbackId = FeedbackService().submit(dto, payload);
		vo->success(oatpp::String(feedbackId.c_str()));
		SysLogService::write(payload, nullptr, syslog::msg::kModuleMine, syslog::msg::kContentFeedback,
			kPathFeedback, "POST", "", 1);
	}
	catch (const std::invalid_argument& e)
	{
		std::cerr << "[" << kPathFeedback << "] invalid argument: " << e.what() << std::endl;
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = oatpp::String(e.what());
		SysLogService::write(payload, nullptr, syslog::msg::kModuleMine, syslog::msg::kContentFeedback,
			kPathFeedback, "POST", "", 0, syslog::msg::kFailParamInvalid);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[" << kPathFeedback << "] " << e.what() << std::endl;
		vo->init(nullptr, RS_SERVER_ERROR);
		vo->message = oatpp::String(e.what());
		SysLogService::write(payload, nullptr, syslog::msg::kModuleMine, syslog::msg::kContentFeedback,
			kPathFeedback, "POST", "", 0, syslog::msg::kFailServerError);
	}
	return vo;
}

StringJsonVO::Wrapper MyController::execSubmitContactCustomer(
	const ContactCustomerSubmitDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	auto vo = StringJsonVO::createShared();

	try
	{
		const std::string contactId = ContactCustomerService().submit(dto, payload);
		vo->success(oatpp::String(contactId.c_str()));
		SysLogService::write(payload, nullptr, syslog::msg::kModuleMine, syslog::msg::kContentContact,
			kPathContact, "POST", "", 1);
	}
	catch (const std::invalid_argument& e)
	{
		std::cerr << "[" << kPathContact << "] invalid argument: " << e.what() << std::endl;
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = oatpp::String(e.what());
		SysLogService::write(payload, nullptr, syslog::msg::kModuleMine, syslog::msg::kContentContact,
			kPathContact, "POST", "", 0, syslog::msg::kFailParamInvalid);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[" << kPathContact << "] " << e.what() << std::endl;
		vo->init(nullptr, RS_SERVER_ERROR);
		vo->message = oatpp::String(e.what());
		SysLogService::write(payload, nullptr, syslog::msg::kModuleMine, syslog::msg::kContentContact,
			kPathContact, "POST", "", 0, syslog::msg::kFailServerError);
	}
	return vo;
}
