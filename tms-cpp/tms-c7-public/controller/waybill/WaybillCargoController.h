#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/23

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
#include "domain/dto/waybill/WaybillCargoDTO.h"
#include "domain/vo/waybill/LoadUnloadDetailVO.h"
#include "domain/vo/waybill/ModifyLeadSealVO.h"

#include "service/waybill/WaybillService.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class WaybillCargoController : public oatpp::web::server::api::ApiController
{
public:
    explicit WaybillCargoController(std::shared_ptr<ObjectMapper> objectMapper,
        std::shared_ptr<WaybillApiService> service = std::make_shared<WaybillService>())
        : ApiController(objectMapper), service(std::move(service))
    {
        setDefaultAuthorizationHandler(std::make_shared<CustomerAuthorizeHandler>());
    }

    static std::shared_ptr<WaybillCargoController> createShared(
        OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper),
        std::shared_ptr<WaybillApiService> service = std::make_shared<WaybillService>())
    {
        return std::make_shared<WaybillCargoController>(objectMapper, std::move(service));
    }

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.cargo-write.add"), addWaybillCargo,
        LoadUnloadDetailJsonVO::Wrapper, ZH_WORDS_GETTER("waybill.tag"),
        addCargoExamples(info, cargoExample(), WaybillCargoDTO::Wrapper::Class::getType());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/add-load-unload", addWaybillCargo,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execAddWaybillCargo(request, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.cargo-write.modify"), modifyWaybillCargo,
        LoadUnloadDetailJsonVO::Wrapper, ZH_WORDS_GETTER("waybill.tag"),
        addCargoExamples(info, cargoEditExample(), WaybillCargoEditDTO::Wrapper::Class::getType());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/modify-load-unload", modifyWaybillCargo,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execModifyWaybillCargo(request, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.cargo-write.seal"), modifyWaybillSeal,
        ModifyLeadSealJsonVO::Wrapper, ZH_WORDS_GETTER("waybill.tag"),
        addSealExamples(info, sealExample(), WaybillSealEditDTO::Wrapper::Class::getType());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/modify-lead-seal", modifyWaybillSeal,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execModifyWaybillSeal(request, authObject->getPayload()));

private:
    const std::shared_ptr<WaybillApiService> service;

    static void addCargoExamples(const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info,
        const oatpp::Any& request, oatpp::data::mapping::type::Type* type);
    static void addSealExamples(const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info,
        const oatpp::Any& request, oatpp::data::mapping::type::Type* type);
    template<class ResponseVO, class RequestDTO, class Validate, class Operation>
    typename ResponseVO::Wrapper execWrite(const std::shared_ptr<IncomingRequest>& request,
        const PayloadDTO& actor, const char* content, const char* url, const char* method,
        Validate validate, Operation operation);

    static WaybillCargoDTO::Wrapper cargoExample();
    static WaybillCargoEditDTO::Wrapper cargoEditExample();
    static WaybillSealEditDTO::Wrapper sealExample();

    LoadUnloadDetailJsonVO::Wrapper execAddWaybillCargo(const std::shared_ptr<IncomingRequest>& request,
        const PayloadDTO& actor);
    LoadUnloadDetailJsonVO::Wrapper execModifyWaybillCargo(const std::shared_ptr<IncomingRequest>& request,
        const PayloadDTO& actor);
    ModifyLeadSealJsonVO::Wrapper execModifyWaybillSeal(const std::shared_ptr<IncomingRequest>& request,
        const PayloadDTO& actor);
};

#include OATPP_CODEGEN_END(ApiController)
