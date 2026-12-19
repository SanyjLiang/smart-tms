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

#ifndef _ETCPAYCONTROLLER_H_
#define _ETCPAYCONTROLLER_H_

#include "domain/dto/driver-cost/EtcPayDTO.h"
#include "domain/vo/driver-cost/EtcPayVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("etc-pay.tag")

class EtcPayController : public oatpp::web::server::api::ApiController
{
    // 添加访问定义
    API_ACCESS_DECLARE(EtcPayController);
public:
    // 定义新增 ETC 费用接口描述
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("etc-pay.add-etc-pay.summary"), addEtcPay, EtcPayJsonVO::Wrapper, API_TAG);

    // 定义新增 ETC 费用接口端点
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/driver-cost/add-etc-pay", addEtcPay, BODY_DTO(EtcPayAddDTO::Wrapper, dto), executeAddEtcPay(dto, authObject ? authObject->getPayload().getId() : ""));

    // 定义编辑 ETC 费用接口描述
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("etc-pay.modify-etc-pay.summary"), modifyEtcPay, EtcPayJsonVO::Wrapper, API_TAG );

    // 定义编辑 ETC 费用接口端点
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/driver-cost/modify-etc-pay", modifyEtcPay, BODY_DTO(EtcPayModifyDTO::Wrapper, dto), executeModifyEtcPay(dto, authObject ? authObject->getPayload().getId() : ""));

private:
    // 新增 ETC 费用
    EtcPayJsonVO::Wrapper executeAddEtcPay(const EtcPayAddDTO::Wrapper& dto, const std::string& driverId);

    // 编辑 ETC 费用
    EtcPayJsonVO::Wrapper executeModifyEtcPay(const EtcPayModifyDTO::Wrapper& dto, const std::string& driverId);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // _ETCPAYCONTROLLER_H_