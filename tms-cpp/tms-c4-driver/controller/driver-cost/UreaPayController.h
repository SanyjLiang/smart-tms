#pragma once

/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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

#ifndef _UREAPAYCONTROLLER_H_
#define _UREAPAYCONTROLLER_H_

#include "domain/dto/driver-cost/UreaPayDTO.h"
#include "domain/vo/driver-cost/UreaPayVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("urea-pay.tag")

class UreaPayController : public oatpp::web::server::api::ApiController
{
    // 添加访问定义
    API_ACCESS_DECLARE(UreaPayController);
public:
    // 定义新增 尿素 费用接口描述
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("urea-pay.add-urea-pay.summary"), addUreaPay, UreaPayJsonVO::Wrapper, API_TAG);

    // 定义新增 尿素 费用接口端点
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/driver-cost/add-urea-pay", addUreaPay, BODY_DTO(UreaPayAddDTO::Wrapper, dto), executeAddUreaPay(dto, authObject ? authObject->getPayload().getId() : ""));

private:
    // 新增尿素费用
    UreaPayJsonVO::Wrapper executeAddUreaPay(const UreaPayAddDTO::Wrapper& dto, const std::string& driverId);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // _UREAPAYCONTROLLER_H_



