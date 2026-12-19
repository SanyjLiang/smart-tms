#pragma once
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
#ifndef _MY_CONTROLLER_
#define _MY_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/agreement/AgreementJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "../../domain/dto/my_dto/feedbackdto.h"
#include "../../domain/dto/my_dto/contact_customer_dto.hpp"


#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("my.tags.t1")
class MyController : public oatpp::web::server::api::ApiController {
	API_ACCESS_DECLARE(MyController);
public:
	//用户协议，文档宏
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.user-agreement.summary"),
		getUserAgreement, AgreementJsonVO::Wrapper, API_TAG);
	//路由宏
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/mine/query-user-agreement",
		getUserAgreement, REQUEST(std::shared_ptr<IncomingRequest>, request),
		execGetAgreement(request, authObject->getPayload(), "user_agreement"));

	//隐私条款，文档宏
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.privacy-policy.summary"),
		getPrivacyPolicy, AgreementJsonVO::Wrapper, API_TAG);
	//路由宏
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/mine/query-privacy-policy",
		getPrivacyPolicy, REQUEST(std::shared_ptr<IncomingRequest>, request),
		execGetAgreement(request, authObject->getPayload(), "privacy_agreement"));

	//意见反馈，文档宏
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.feedback.summary"),
		submitFeedback, StringJsonVO::Wrapper, API_TAG,
		info->addConsumes<FeedbackSubmitDTO::Wrapper>("application/json");
	);
	//路由宏：改为 JSON 提交，图片走 imageUrlList
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-feedback",
		submitFeedback, BODY_DTO(FeedbackSubmitDTO::Wrapper, dto),
		execSubmitFeedback(dto, authObject->getPayload()));

	//联系客服，文档宏
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.contact-service.summary"),
		submitContactCustomer, StringJsonVO::Wrapper, API_TAG,
		info->addConsumes<ContactCustomerSubmitDTO::Wrapper>("application/json");
	);
	//路由宏：由 GET 改为 POST，接收留言内容
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-customer-service",
		submitContactCustomer, BODY_DTO(ContactCustomerSubmitDTO::Wrapper, dto),
		execSubmitContactCustomer(dto, authObject->getPayload()));

private:
	//协议与隐私共用一套查询逻辑，按 type 区分
	AgreementJsonVO::Wrapper execGetAgreement(
		const std::shared_ptr<IncomingRequest>& request,
		const PayloadDTO& payload,
		const std::string& type);
	StringJsonVO::Wrapper execSubmitFeedback(
		const FeedbackSubmitDTO::Wrapper& dto,
		const PayloadDTO& payload);
	StringJsonVO::Wrapper execSubmitContactCustomer(
		const ContactCustomerSubmitDTO::Wrapper& dto,
		const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif 
