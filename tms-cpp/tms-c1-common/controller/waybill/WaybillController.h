#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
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
#ifndef _WAYBILLCONTROLLER_H_
#define _WAYBILLCONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"

#include "domain/dto/waybill/WaybillSealDTO.h"
#include "domain/vo/waybill/WaybillSealVO.h"
#include "domain/dto/waybill/WaybillLoadUnloadAddDTO.h"
#include "domain/vo/waybill/WaybillLoadUnloadVO.h"
#include "domain/dto/waybill/WaybillLoadUnloadModifyDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class WaybillController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(WaybillController);

public:
    // 修改铅封号
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.mod-lead-seal.summary"),
        modLeadSeal,
        WaybillSealJsonVO::Wrapper,
        API_TAG
    );
    ENDPOINT(
        API_M_POST,
        "/app/common/waybill/modify-lead-seal",
        modLeadSeal,
        BODY_DTO(WaybillSealDTO::Wrapper, dto),
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        API_HANDLER_AUTH_PARAME
    ) {
        const auto& payload = authObject->getPayload();
        const auto result = executeModifySeal(dto, payload);

        recordOperation(
            *request,
            payload,
            ZH_WORDS_GETTER("waybill.mod-lead-seal.summary"),
            *result.get()
        );

        return createDtoResponse(Status::CODE_200, result);
    }


    // 新增装卸货
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.add-load-unload.summary"),
        addLoadUnload,
        WaybillLoadUnloadJsonVO::Wrapper,
        API_TAG
    );
    ENDPOINT(
        API_M_POST,
        "/app/common/waybill/add-load-unload",
        addLoadUnload,
        BODY_DTO(WaybillLoadUnloadAddDTO::Wrapper, dto),
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        API_HANDLER_AUTH_PARAME
    ) {
        const auto& payload = authObject->getPayload();
        const auto result = executeAddLoadUnload(dto, payload);

        recordOperation(
            *request,
            payload,
            ZH_WORDS_GETTER("waybill.add-load-unload.summary"),
            *result.get()
        );

        return createDtoResponse(Status::CODE_200, result);
    }

    // 修改装卸货
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("waybill.modify-load-unload.summary"),
        modifyLoadUnload,
        WaybillLoadUnloadJsonVO::Wrapper,
        API_TAG
    );
    ENDPOINT(
        API_M_POST,
        "/app/common/waybill/modify-load-unload",
        modifyLoadUnload,
        BODY_DTO(WaybillLoadUnloadModifyDTO::Wrapper, dto),
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        API_HANDLER_AUTH_PARAME
    ) {
        const auto& payload = authObject->getPayload();
        const auto result = executeModifyLoadUnload(dto, payload);

        recordOperation(
            *request,
            payload,
            ZH_WORDS_GETTER("waybill.modify-load-unload.summary"),
            *result.get()
        );

        return createDtoResponse(Status::CODE_200, result);
    }

private:
    // 修改铅封号
    WaybillSealJsonVO::Wrapper executeModifySeal(
        const WaybillSealDTO::Wrapper& dto,
        const PayloadDTO& payload
    );
    void recordOperation(
        const IncomingRequest& request,
        const PayloadDTO& payload,
        const std::string& content,
        const NoDataJsonVO& result
    );

    // 新增装卸货
    WaybillLoadUnloadJsonVO::Wrapper executeAddLoadUnload(
        const WaybillLoadUnloadAddDTO::Wrapper& dto,
        const PayloadDTO& payload
    );

    // 修改装卸货
    WaybillLoadUnloadJsonVO::Wrapper executeModifyLoadUnload(
        const WaybillLoadUnloadModifyDTO::Wrapper& dto,
        const PayloadDTO& payload
    );
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILLCONTROLLER_H_